/**
 * @file Mesh.hpp
 * @brief Declara la carga y dibujo de mallas OBJ
 */
#pragma once
#include <glad/gl.h>
#include "Node.hpp"
#include <string>

/**
 * @brief Recurso de malla 3D subido a GPU
 */
class Mesh : public Node
{
public:
    Mesh() = default;

    /**
     * @brief Libera el VAO y VBO de la malla
     */
    ~Mesh();

    Mesh(const Mesh&) = delete;
    Mesh& operator=(const Mesh&) = delete;

    Mesh(Mesh&&) = delete;
    Mesh& operator=(Mesh&&) = delete;

    /**
     * @brief Carga un objeto concreto de un archivo OBJ
     */
    bool load_from_obj(
        const std::string& path,
        const std::string& object_name = {}
    );

    /**
     * @brief Enlaza el VAO de la malla
     */
    void bind() const;

    /**
     * @brief Dibuja la malla asumiendo que su VAO ya esta enlazado
     */
    void draw_bound() const;

    /**
     * @brief Devuelve el centro local de la esfera envolvente
     */
    const glm::vec3& get_bounds_center() const;

    /**
     * @brief Devuelve el radio local de la esfera envolvente
     */
    float get_bounds_radius() const;

private:
    /**
     * @brief Libera recursos GPU y reinicia datos de dibujo
     */
    void clear_gpu();

    GLuint vao_ = 0;
    GLuint vbo_ = 0;
    GLsizei vertex_count_ = 0;
    glm::vec3 bounds_center_{ 0.f };
    float bounds_radius_ = 0.f;
};
