/**
 * @file Texture.hpp
 * @brief Declara una envoltura RAII para texturas OpenGL
 */
#pragma once

#include <glad/gl.h>
#include <string>

/**
 * @brief Gestiona la vida de una textura OpenGL
 *
 * La clase evita borrados manuales dispersos en el renderer y permite mover
 * texturas sin copiar el identificador OpenGL.
 */
class Texture
{
public:
    Texture() = default;
    ~Texture();

    Texture(const Texture&) = delete;
    Texture& operator=(const Texture&) = delete;

    Texture(Texture&& other) noexcept;
    Texture& operator=(Texture&& other) noexcept;

    /**
     * @brief Carga una textura RGB desde disco
     */
    bool load_rgb(const std::string& path);

    /**
     * @brief Carga una textura RGBA desde disco
     */
    bool load_rgba(const std::string& path);

    /**
     * @brief Libera la textura actual si existe
     */
    void reset();

    /**
     * @brief Devuelve el identificador OpenGL de la textura
     */
    GLuint id() const;

    /**
     * @brief Indica si la textura contiene un recurso valido
     */
    bool valid() const;

private:
    GLuint id_ = 0;
};
