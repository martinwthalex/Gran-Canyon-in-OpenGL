#pragma once
#include <glad/gl.h>

class Billboard
{
public:
    
    // Destructor 

    ~Billboard();

    //Crea 2 triangulos usando Uv para mostrar rocas

    void create_unit_quad();
    void bind() const;
    void draw_bound() const;

private:
    GLuint vao_ = 0, vbo_ = 0;
};
