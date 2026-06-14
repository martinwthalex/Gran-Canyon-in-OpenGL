#pragma once
#include <glad/gl.h>
#include "Node.hpp"
#include <string>

class Mesh : public Node
{
public:
    
    // Constructor (por defecto) y destructor
    
    Mesh() = default;
    ~Mesh();

    // Se elimina el constructor de copia y la sobrecarga de asignacion

    Mesh(const Mesh&) = delete;
    Mesh& operator=(const Mesh&) = delete;

    Mesh(Mesh&&) = delete;
    Mesh& operator=(Mesh&&) = delete;

    // Carga un objeto concreto de un archivo OBJ y calcula normales planas

    bool load_from_obj(
        const std::string& path,
        const std::string& object_name = {}
    );

    void bind() const;
    void draw_bound() const;

    const glm::vec3& get_bounds_center() const;
    float get_bounds_radius() const;

private:
    void clear_gpu();

    GLuint vao_ = 0;
    GLuint vbo_ = 0;
    GLsizei vertex_count_ = 0;
    glm::vec3 bounds_center_{ 0.f };
    float bounds_radius_ = 0.f;
};
