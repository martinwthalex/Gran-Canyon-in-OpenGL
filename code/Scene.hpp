#pragma once
#include "Camera.hpp"
#include "Mesh.hpp"
#include "Terrain.hpp"
#include "Billboard.hpp"
#include "Skybox.hpp"

class Scene
{
public:
    
    Scene();

    void update(float dt);

public:
    
    Camera camera;
    Mesh   test_mesh;
    Terrain terrain;
    Billboard rock;
    Skybox skybox;

    // Animación del sol

    float sun_time = 0.f;                           // tiempo acumulado
    float sun_speed = 0.5f;                         // radianes/seg (lento)
    glm::vec3 sun_axis = glm::vec3(0.f, 0.f, 1.f); // eje de rotación Z
    glm::vec3 sun_base_dir = glm::normalize(glm::vec3(-0.3f, -1.0f, -0.2f));

    // Direccion y color de la luz

    glm::vec3 light_dir = glm::vec3(-0.3f, -1.f, -0.2f);
    glm::vec3 light_color = glm::vec3(1.f);

    // Heightmap y parametros del terreno

    std::string terrain_heightmap_path;
    std::string terrain_diffuse_path;
    unsigned terrain_grid_w = 256, terrain_grid_h = 256;
    float terrain_size_x = 200.f, terrain_size_z = 200.f;
    float terrain_max_height = 35.f;

    // Skybox y sus caras

    std::string skybox_dir;
    std::string sky_rt, sky_lf, sky_up, sky_dn, sky_ft, sky_bk;

    struct TreeInstance { std::string texture; glm::vec3 pos; float scale; };
    std::vector<TreeInstance> rocks;

    float  time = 0.f;

    void build_from_loaded_data();

};
