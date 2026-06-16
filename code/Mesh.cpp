/**
 * @file Mesh.cpp
 * @brief Implementa la carga de OBJ y sus recursos GPU
 */
#include "Mesh.hpp"

#include <SDL3/SDL.h>
#include <glm.hpp>
#include <cstddef>
#include <exception>
#include <fstream>
#include <sstream>
#include <vector>

namespace
{
    struct ObjIndex
    {
        int position = 0;
        int uv = 0;
    };

    struct Vertex
    {
        glm::vec3 position;
        glm::vec3 normal;
        glm::vec2 uv;
    };

    int resolve_index(int index, size_t count)
    {
        if (index > 0)
            return index - 1;

        if (index < 0)
            return int(count) + index;

        return -1;
    }

    bool parse_face_index(const std::string& token, ObjIndex& result)
    {
        std::istringstream stream(token);
        std::string position;
        std::string uv;

        if (!std::getline(stream, position, '/') || position.empty())
            return false;

        std::getline(stream, uv, '/');
        result.position = std::stoi(position);
        result.uv = uv.empty() ? 0 : std::stoi(uv);
        return true;
    }
}

Mesh::~Mesh()
{
    clear_gpu();
}

void Mesh::clear_gpu()
{
    if (vbo_) glDeleteBuffers(1, &vbo_);
    if (vao_) glDeleteVertexArrays(1, &vao_);
    vbo_ = 0;
    vao_ = 0;
    vertex_count_ = 0;
    bounds_center_ = glm::vec3(0.f);
    bounds_radius_ = 0.f;
}

bool Mesh::load_from_obj(
    const std::string& path,
    const std::string& object_name)
{
    clear_gpu();

    std::ifstream file(path);
    if (!file.is_open())
    {
        SDL_Log("Cannot open OBJ file: %s", path.c_str());
        return false;
    }

    std::vector<glm::vec3> positions;
    std::vector<glm::vec2> uvs;
    std::vector<Vertex> vertices;
    std::string current_object;
    std::string line;
    unsigned line_number = 0;

    try
    {
        while (std::getline(file, line))
        {
            ++line_number;
            std::istringstream stream(line);
            std::string key;
            stream >> key;

            if (key == "o")
            {
                stream >> current_object;
            }
            else if (key == "v")
            {
                glm::vec3 loaded_position;
                stream >>
                    loaded_position.x >>
                    loaded_position.y >>
                    loaded_position.z;
                positions.push_back(loaded_position);
            }
            else if (key == "vt")
            {
                glm::vec2 uv;
                stream >> uv.x >> uv.y;
                uvs.push_back(uv);
            }
            else if (
                key == "f" &&
                (object_name.empty() || current_object == object_name))
            {
                std::vector<ObjIndex> face;
                std::string token;
                while (stream >> token)
                {
                    ObjIndex index;
                    if (!parse_face_index(token, index))
                        return false;

                    face.push_back(index);
                }

                if (face.size() < 3)
                    return false;

                for (size_t i = 1; i + 1 < face.size(); ++i)
                {
                    const ObjIndex triangle[3] = {
                        face[0],
                        face[i],
                        face[i + 1]
                    };

                    glm::vec3 triangle_positions[3];
                    glm::vec2 triangle_uvs[3]{};

                    for (size_t vertex = 0; vertex < 3; ++vertex)
                    {
                        const int position_index = resolve_index(
                            triangle[vertex].position,
                            positions.size()
                        );
                        const int uv_index = resolve_index(
                            triangle[vertex].uv,
                            uvs.size()
                        );

                        if (
                            position_index < 0 ||
                            position_index >= int(positions.size()))
                        {
                            SDL_Log(
                                "Invalid OBJ position at line %u",
                                line_number
                            );
                            return false;
                        }

                        triangle_positions[vertex] = positions[position_index];
                        if (uv_index >= 0 && uv_index < int(uvs.size()))
                            triangle_uvs[vertex] = uvs[uv_index];
                    }

                    const glm::vec3 cross_product = glm::cross(
                        triangle_positions[1] - triangle_positions[0],
                        triangle_positions[2] - triangle_positions[0]
                    );
                    const float normal_length = glm::length(cross_product);
                    if (normal_length <= 0.f)
                        continue;

                    const glm::vec3 normal = cross_product / normal_length;
                    for (size_t vertex = 0; vertex < 3; ++vertex)
                    {
                        vertices.push_back({
                            triangle_positions[vertex],
                            normal,
                            triangle_uvs[vertex]
                        });
                    }
                }
            }
        }
    }
    catch (const std::exception& error)
    {
        SDL_Log(
            "OBJ error at line %u in %s: %s",
            line_number,
            path.c_str(),
            error.what()
        );
        return false;
    }

    if (vertices.empty())
    {
        SDL_Log(
            "OBJ object not found or empty: %s in %s",
            object_name.c_str(),
            path.c_str()
        );
        return false;
    }

    glm::vec3 bounds_min = vertices.front().position;
    glm::vec3 bounds_max = vertices.front().position;
    for (const Vertex& vertex : vertices)
    {
        bounds_min = glm::min(bounds_min, vertex.position);
        bounds_max = glm::max(bounds_max, vertex.position);
    }

    bounds_center_ = (bounds_min + bounds_max) * 0.5f;
    for (const Vertex& vertex : vertices)
    {
        bounds_radius_ = glm::max(
            bounds_radius_,
            glm::length(vertex.position - bounds_center_)
        );
    }

    glGenVertexArrays(1, &vao_);
    glGenBuffers(1, &vbo_);

    glBindVertexArray(vao_);
    glBindBuffer(GL_ARRAY_BUFFER, vbo_);
    glBufferData(
        GL_ARRAY_BUFFER,
        vertices.size() * sizeof(Vertex),
        vertices.data(),
        GL_STATIC_DRAW
    );

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(
        0,
        3,
        GL_FLOAT,
        GL_FALSE,
        sizeof(Vertex),
        reinterpret_cast<void*>(offsetof(Vertex, position))
    );

    glEnableVertexAttribArray(1);
    glVertexAttribPointer(
        1,
        3,
        GL_FLOAT,
        GL_FALSE,
        sizeof(Vertex),
        reinterpret_cast<void*>(offsetof(Vertex, normal))
    );

    glEnableVertexAttribArray(2);
    glVertexAttribPointer(
        2,
        2,
        GL_FLOAT,
        GL_FALSE,
        sizeof(Vertex),
        reinterpret_cast<void*>(offsetof(Vertex, uv))
    );

    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);

    vertex_count_ = GLsizei(vertices.size());
    SDL_Log(
        "OBJ loaded: %s object=%s vertices=%d",
        path.c_str(),
        object_name.c_str(),
        vertex_count_
    );
    return true;
}

void Mesh::bind() const
{
    glBindVertexArray(vao_);
}

void Mesh::draw_bound() const
{
    glDrawArrays(GL_TRIANGLES, 0, vertex_count_);
}

const glm::vec3& Mesh::get_bounds_center() const
{
    return bounds_center_;
}

float Mesh::get_bounds_radius() const
{
    return bounds_radius_;
}
