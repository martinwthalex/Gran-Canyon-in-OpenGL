#pragma once
#include <glad/gl.h>
#include <glm.hpp>
#include <string>
#include <vector>
#include "Node.hpp"

class Terrain : public Node
{
public:
    
    // Constructor por defecto
    
    Terrain() = default;
    
    // Destructor que llama a la funcion clearGPU
    
    ~Terrain();

    Terrain(const Terrain&) = delete;
    Terrain& operator=(const Terrain&) = delete;

    Terrain(Terrain&&) = delete;
    Terrain& operator=(Terrain&&) = delete;

    // Carga heightmap que es un PNG en escala de grises y genera una malla

    bool build_from_heightmap(
        const std::string& heightmap_path,
        unsigned grid_w, unsigned grid_h,
        float world_size_x, float world_size_z,
        float max_height
    );

    // Dibuja el terreno

    void draw() const;

    float get_height_at(float world_x, float world_z) const;

private:
    
    // Funcion que se llama desde el destructor para limpiar la GPU

    void clear_gpu();

    // Funcion para las normales del terreno

    void compute_normals(
        std::vector<glm::vec3>& positions,
        const std::vector<unsigned>& indices,
        std::vector<glm::vec3>& normals
    );

private:
    GLuint vao_ = 0;
    GLuint vbo_ = 0;
    GLuint ebo_ = 0;

    GLsizei index_count_ = 0;

    std::vector<float> heights_;
    unsigned grid_w_ = 0;
    unsigned grid_h_ = 0;
    float world_size_x_ = 0.f;
    float world_size_z_ = 0.f;
};
