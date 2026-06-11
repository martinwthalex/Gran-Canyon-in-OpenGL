#pragma once
#include <glad/gl.h>
#include <string>

class Skybox
{
public:
    ~Skybox();

    // Se inilcializa el skybox con todas sus caras

    bool init(const std::string& cubemap_dir,
        const std::string& right,
        const std::string& left,
        const std::string& top,
        const std::string& bottom,
        const std::string& front,
        const std::string& back);

    // Se dibuja el skybox

    void draw(GLuint program) const;

    // Devuelve el id de tetura para el cubemap

    GLuint texture_id() const { return cubemap_tex_; }

private:
    void clear_gpu();

    GLuint vao_ = 0;
    GLuint vbo_ = 0;
    GLuint cubemap_tex_ = 0;
};
