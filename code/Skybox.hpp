/**
 * @file Skybox.hpp
 * @brief Declara el skybox basado en cubemap
 */
#pragma once
#include <glad/gl.h>
#include <string>

/**
 * @brief Carga y dibuja un cubemap de fondo
 */
class Skybox
{
public:
    /**
     * @brief Libera la textura cubemap y la geometria
     */
    ~Skybox();

    /**
     * @brief Inicializa el cubemap con sus seis caras
     */
    bool init(const std::string& cubemap_dir,
        const std::string& right,
        const std::string& left,
        const std::string& top,
        const std::string& bottom,
        const std::string& front,
        const std::string& back);

    /**
     * @brief Dibuja el cubo del skybox
     */
    void draw() const;

    /**
     * @brief Devuelve el identificador OpenGL del cubemap
     */
    GLuint texture_id() const { return cubemap_tex_; }

private:
    /**
     * @brief Libera recursos GPU del skybox
     */
    void clear_gpu();

    GLuint vao_ = 0;
    GLuint vbo_ = 0;
    GLuint cubemap_tex_ = 0;
};
