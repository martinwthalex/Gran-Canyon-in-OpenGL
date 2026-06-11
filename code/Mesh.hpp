#pragma once
#include <glad/gl.h>
#include "Node.hpp"

class Mesh : public Node
{
public:
    
    // Constructor (por defecto) y destructor
    
    Mesh() = default;
    ~Mesh();

    // Se elimina el constructor de copia y la sobrecarga de asignacion

    Mesh(const Mesh&) = delete;
    Mesh& operator=(const Mesh&) = delete;

    Mesh(Mesh&& other) noexcept;
    Mesh& operator=(Mesh&& other) noexcept;

    void create_cube();
    void draw() const;

private:
    GLuint vao_ = 0;
    GLuint vbo_ = 0;
    GLsizei vertex_count_ = 0;
};
