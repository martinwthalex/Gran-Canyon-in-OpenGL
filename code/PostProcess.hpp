/**
 * @file PostProcess.hpp
 * @brief Declara el framebuffer de postproceso
 */
#pragma once
#include <glad/gl.h>

/**
 * @brief Gestiona un FBO para aplicar efectos a pantalla completa
 */
class PostProcess
{
public:
    /**
     * @brief Libera FBO, texturas y quad de pantalla
     */
    ~PostProcess();

    /**
     * @brief Inicializa el quad y el framebuffer
     */
    void init(int width, int height);

    /**
     * @brief Recrea el framebuffer si cambia el tamano
     */
    void resize(int width, int height);

    /**
     * @brief Activa el FBO como destino de render
     */
    void begin();

    /**
     * @brief Vuelve al framebuffer por defecto
     */
    void end();

    /**
     * @brief Devuelve la textura de color generada por el FBO
     */
    GLuint color_texture() const { return color_tex_; }

    /**
     * @brief Dibuja el quad a pantalla completa
     */
    void draw() const;

private:
    /**
     * @brief Crea el FBO y sus adjuntos
     */
    void create_fbo(int w, int h);

    /**
     * @brief Destruye el FBO y sus adjuntos
     */
    void destroy_fbo();

private:
    int w_ = 0, h_ = 0;

    GLuint fbo_ = 0;
    GLuint color_tex_ = 0;
    GLuint depth_rbo_ = 0;

    GLuint quad_vao_ = 0;
    GLuint quad_vbo_ = 0;
};
