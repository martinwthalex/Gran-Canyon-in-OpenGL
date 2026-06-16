/**
 * @file Texture.cpp
 * @brief Implementa la gestion RAII de texturas OpenGL
 */
#include "Texture.hpp"
#include "opengl-recipes.hpp"

Texture::~Texture()
{
    reset();
}

Texture::Texture(Texture&& other) noexcept
    : id_(other.id_)
{
    other.id_ = 0;
}

Texture& Texture::operator=(Texture&& other) noexcept
{
    if (this != &other)
    {
        reset();
        id_ = other.id_;
        other.id_ = 0;
    }

    return *this;
}

bool Texture::load_rgb(const std::string& path)
{
    reset();
    id_ = udit::create_texture_2d_rgb(path);
    return valid();
}

bool Texture::load_rgba(const std::string& path)
{
    reset();
    id_ = udit::create_texture_2d_rgba(path);
    return valid();
}

void Texture::reset()
{
    if (id_)
        glDeleteTextures(1, &id_);

    id_ = 0;
}

GLuint Texture::id() const
{
    return id_;
}

bool Texture::valid() const
{
    return id_ != 0;
}
