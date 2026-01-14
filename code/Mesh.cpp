#include "Mesh.hpp"
#include <utility>

Mesh::~Mesh()
{
    if (vbo_) glDeleteBuffers(1, &vbo_);
    if (vao_) glDeleteVertexArrays(1, &vao_);
}

Mesh::Mesh(Mesh&& other) noexcept
{
    vao_ = std::exchange(other.vao_, 0);
    vbo_ = std::exchange(other.vbo_, 0);
    vertex_count_ = std::exchange(other.vertex_count_, 0);
}

Mesh& Mesh::operator=(Mesh&& other) noexcept
{
    if (this != &other)
    {
        if (vbo_) glDeleteBuffers(1, &vbo_);
        if (vao_) glDeleteVertexArrays(1, &vao_);

        vao_ = std::exchange(other.vao_, 0);
        vbo_ = std::exchange(other.vbo_, 0);
        vertex_count_ = std::exchange(other.vertex_count_, 0);
    }
    return *this;
}

void Mesh::create_cube()
{
    const float cube[] = {
        // back
        -1,-1,-1,  1,-1,-1,  1, 1,-1,
         1, 1,-1, -1, 1,-1, -1,-1,-1,
        // front
        -1,-1, 1,  1,-1, 1,  1, 1, 1,
         1, 1, 1, -1, 1, 1, -1,-1, 1,
        // left
        -1, 1, 1, -1, 1,-1, -1,-1,-1,
        -1,-1,-1, -1,-1, 1, -1, 1, 1,
        // right
         1, 1, 1,  1, 1,-1,  1,-1,-1,
         1,-1,-1,  1,-1, 1,  1, 1, 1,
        // bottom
        -1,-1,-1,  1,-1,-1,  1,-1, 1,
         1,-1, 1, -1,-1, 1, -1,-1,-1,
        // top
        -1, 1,-1,  1, 1,-1,  1, 1, 1,
         1, 1, 1, -1, 1, 1, -1, 1,-1
    };

    vertex_count_ = 36;

    glGenVertexArrays(1, &vao_);
    glGenBuffers(1, &vbo_);

    glBindVertexArray(vao_);
    glBindBuffer(GL_ARRAY_BUFFER, vbo_);
    glBufferData(GL_ARRAY_BUFFER, sizeof(cube), cube, GL_STATIC_DRAW);

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);

    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void Mesh::draw() const
{
    glBindVertexArray(vao_);
    glDrawArrays(GL_TRIANGLES, 0, vertex_count_);
    glBindVertexArray(0);
}
