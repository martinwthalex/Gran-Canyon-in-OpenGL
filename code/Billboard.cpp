/**
 * @file Billboard.cpp
 * @brief Implementa la geometria de billboard
 */
#include "Billboard.hpp"

Billboard::~Billboard()
{
    if (vbo_) glDeleteBuffers(1, &vbo_);
    if (vao_) glDeleteVertexArrays(1, &vao_);
}

void Billboard::create_unit_quad()
{
    if (vbo_) glDeleteBuffers(1, &vbo_);
    if (vao_) glDeleteVertexArrays(1, &vao_);
    vbo_ = 0;
    vao_ = 0;
    
    // Dibuja un quad vertical de una unidad centrado en el origen

    const float v[] = {
        // pos              // uv
        -0.5f, 0.0f, 0.0f,   0.0f, 0.0f,
         0.5f, 0.0f, 0.0f,   1.0f, 0.0f,
         0.5f, 1.0f, 0.0f,   1.0f, 1.0f,

         0.5f, 1.0f, 0.0f,   1.0f, 1.0f,
        -0.5f, 1.0f, 0.0f,   0.0f, 1.0f,
        -0.5f, 0.0f, 0.0f,   0.0f, 0.0f
    };

    glGenVertexArrays(1, &vao_);
    glGenBuffers(1, &vbo_);

    glBindVertexArray(vao_);
    glBindBuffer(GL_ARRAY_BUFFER, vbo_);
    glBufferData(GL_ARRAY_BUFFER, sizeof(v), v, GL_STATIC_DRAW);

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);

    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));

    glBindVertexArray(0);
}

void Billboard::bind() const
{
    glBindVertexArray(vao_);
}

void Billboard::draw_bound() const
{
    glDrawArrays(GL_TRIANGLES, 0, 6);
}
