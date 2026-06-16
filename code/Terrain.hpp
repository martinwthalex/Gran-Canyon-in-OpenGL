/**
 * @file Terrain.hpp
 * @brief Declara el terreno generado desde heightmap
 */
#pragma once
#include <glad/gl.h>
#include <glm.hpp>
#include <string>
#include <vector>
#include "Node.hpp"

/**
 * @brief Malla de elevacion generada a partir de una imagen
 */
class Terrain : public Node
{
public:
    Terrain() = default;

    /**
     * @brief Libera los recursos GPU del terreno
     */
    ~Terrain();

    Terrain(const Terrain&) = delete;
    Terrain& operator=(const Terrain&) = delete;

    Terrain(Terrain&&) = delete;
    Terrain& operator=(Terrain&&) = delete;

    /**
     * @brief Carga un heightmap y genera la malla del terreno
     */
    bool build_from_heightmap(
        const std::string& heightmap_path,
        unsigned grid_w, unsigned grid_h,
        float world_size_x, float world_size_z,
        float max_height
    );

    /**
     * @brief Dibuja el terreno con el VAO actual
     */
    void draw() const;

    /**
     * @brief Devuelve la altura interpolada en coordenadas locales del terreno
     */
    float get_height_at(float world_x, float world_z) const;

private:
    /**
     * @brief Libera VAO, VBO, EBO y datos auxiliares
     */
    void clear_gpu();

    /**
     * @brief Calcula normales suavizadas a partir de triangulos
     */
    void compute_normals(
        std::vector<glm::vec3>& positions,
        const std::vector<unsigned>& indices,
        std::vector<glm::vec3>& normals
    );

private:
    GLuint vao_ = 0;
    GLuint vbo_ = 0;
    GLuint ebo_ = 0;

    GLsizei index_count_ = 0;

    std::vector<float> heights_;
    unsigned grid_w_ = 0;
    unsigned grid_h_ = 0;
    float world_size_x_ = 0.f;
    float world_size_z_ = 0.f;
};
