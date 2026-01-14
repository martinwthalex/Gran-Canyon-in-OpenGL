#pragma once
#include <glad/gl.h>

class Billboard
{
public:
    
    // Destructor 

    ~Billboard();

    //Crea 2 triangulos usando Uv para mostrar rocas

    void create_unit_quad();
    void draw() const;

private:
    GLuint vao_ = 0, vbo_ = 0;
};
