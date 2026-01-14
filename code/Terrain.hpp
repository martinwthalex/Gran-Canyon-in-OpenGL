#pragma once
#include <glad/gl.h>
#include <glm.hpp>
#include <string>
#include <vector>

class Terrain
{
public:
    
    // Constructor por defecto
    
    Terrain() = default;
    
    // Destructor que llama a la funcion clearGPU
    
    ~Terrain();

    Terrain(const Terrain&) = delete;
    Terrain& operator=(const Terrain&) = delete;

    Terrain(Terrain&&) noexcept;
    Terrain& operator=(Terrain&&) noexcept;

    // Carga heightmap que es un PNG en escala de grises y genera una malla

    bool build_from_heightmap(
        const std::string& heightmap_path,
        unsigned grid_w, unsigned grid_h,
        float world_size_x, float world_size_z,
        float max_height
    );

    // Dibuja el terreno

    void draw() const;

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
};
