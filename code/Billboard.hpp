/**
 * @file Billboard.hpp
 * @brief Declara un quad para elementos transparentes
 */
#pragma once
#include <glad/gl.h>

/**
 * @brief Geometria compartida para sprites verticales con textura RGBA
 */
class Billboard
{
public:
    /**
     * @brief Libera los buffers GPU del billboard
     */
    ~Billboard();

    /**
     * @brief Crea un quad vertical de una unidad
     */
    void create_unit_quad();

    /**
     * @brief Enlaza el VAO del billboard
     */
    void bind() const;

    /**
     * @brief Dibuja el billboard asumiendo que su VAO esta enlazado
     */
    void draw_bound() const;

private:
    GLuint vao_ = 0, vbo_ = 0;
};
