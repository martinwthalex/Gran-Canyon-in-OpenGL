#pragma once
#include <glad/gl.h>

class PostProcess
{
public:
    
    // Destructor 

    ~PostProcess();

    // se inicializa obteniendo las dimensiones de la pantalla

    void init(int width, int height);

    // funcion resize que destruye y crea FBO

    void resize(int width, int height);

    void begin(); // render target = FBO
    void end();   // render target = default framebuffer

    GLuint color_texture() const { return color_tex_; }

    // dibuja QUAD en fullscreen

    void draw(GLuint post_program) const;

private:
    
    void create_fbo(int w, int h);
    void destroy_fbo();

private:
    int w_ = 0, h_ = 0;

    GLuint fbo_ = 0;
    GLuint color_tex_ = 0;
    GLuint depth_rbo_ = 0;

    GLuint quad_vao_ = 0;
    GLuint quad_vbo_ = 0;
};
