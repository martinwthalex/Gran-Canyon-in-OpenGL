/**
 * @file PostProcess.cpp
 * @brief Implementa el framebuffer y quad de postproceso
 */
#include "PostProcess.hpp"
#include <SDL3/SDL.h>
#include <stdexcept>

PostProcess::~PostProcess()
{
    destroy_fbo();
    if (quad_vbo_) glDeleteBuffers(1, &quad_vbo_);
    if (quad_vao_) glDeleteVertexArrays(1, &quad_vao_);
}

void PostProcess::init(int width, int height)
{
    if (width <= 0 || height <= 0)
        return;

    // Fullscreen quad (2 tris)
    // pos (x,y), uv (u,v)
    const float quad[] = {
        -1.f, -1.f,  0.f, 0.f,
         1.f, -1.f,  1.f, 0.f,
         1.f,  1.f,  1.f, 1.f,

         1.f,  1.f,  1.f, 1.f,
        -1.f,  1.f,  0.f, 1.f,
        -1.f, -1.f,  0.f, 0.f
    };

    glGenVertexArrays(1, &quad_vao_);
    glGenBuffers(1, &quad_vbo_);

    glBindVertexArray(quad_vao_);
    glBindBuffer(GL_ARRAY_BUFFER, quad_vbo_);
    glBufferData(GL_ARRAY_BUFFER, sizeof(quad), quad, GL_STATIC_DRAW);

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);

    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));

    glBindVertexArray(0);

    create_fbo(width, height);
}

void PostProcess::resize(int width, int height)
{
    if (width <= 0 || height <= 0)
        return;

    if (width == w_ && height == h_) return;
    destroy_fbo();
    create_fbo(width, height);
}

void PostProcess::create_fbo(int w, int h)
{
    w_ = w; h_ = h;

    glGenFramebuffers(1, &fbo_);
    glBindFramebuffer(GL_FRAMEBUFFER, fbo_);

    // Color texture
    glGenTextures(1, &color_tex_);
    glBindTexture(GL_TEXTURE_2D, color_tex_);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB8, w_, h_, 0, GL_RGB, GL_UNSIGNED_BYTE, nullptr);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, color_tex_, 0);

    // Depth renderbuffer
    glGenRenderbuffers(1, &depth_rbo_);
    glBindRenderbuffer(GL_RENDERBUFFER, depth_rbo_);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT24, w_, h_);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, depth_rbo_);

    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
    {
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        throw std::runtime_error("PostProcess FBO is not complete");
    }

    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void PostProcess::destroy_fbo()
{
    if (depth_rbo_) glDeleteRenderbuffers(1, &depth_rbo_);
    if (color_tex_) glDeleteTextures(1, &color_tex_);
    if (fbo_) glDeleteFramebuffers(1, &fbo_);

    depth_rbo_ = 0;
    color_tex_ = 0;
    fbo_ = 0;
}

void PostProcess::begin()
{
    glBindFramebuffer(GL_FRAMEBUFFER, fbo_);
    glViewport(0, 0, w_, h_);
}

void PostProcess::end()
{
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void PostProcess::draw() const
{
    glBindVertexArray(quad_vao_);
    glDrawArrays(GL_TRIANGLES, 0, 6);
    glBindVertexArray(0);
}
