#include "Scene.hpp"
#include <SDL3/SDL.h>
#include <gtc/matrix_transform.hpp>         // translate, rotate, scale, perspective

Scene::Scene()
{

    terrain.build_from_heightmap(
        "assets/heightmaps/heightmap.png",
        256, 256,     // grid resolution
        200.f, 200.f, // tamaño
        30.f          // altura maxima
    );

    skybox.init("assets/skybox", "rt.jpg", "lf.jpg", "up.jpg", "dn.jpg", "ft.jpg", "bk.jpg");

    rock.create_unit_quad();

}

void Scene::update(float dt)
{
    time += dt;
    
    // animaciones automáticas del paisaje

    // ANIMACION DEL SOL Y LA LUZ, COMO SE VA OSCURECIENDO Y ACLARANDO EL MAPA

    sun_time += dt;

    float angle = sun_time * sun_speed;

    glm::mat4 R(1.f);
    R = glm::rotate(R, angle, sun_axis);

    // Aplicar rotación

    glm::vec3 d = glm::vec3(R * glm::vec4(sun_base_dir, 0.0f));
    light_dir = glm::normalize(d);

    // Altura del sol

    float height = glm::clamp(-light_dir.y, 0.0f, 1.0f);

    // Colores

    glm::vec3 warm = glm::vec3(1.0f, 0.55f, 0.25f);
    glm::vec3 white = glm::vec3(1.0f);

    glm::vec3 sun_col = glm::mix(warm, white, height);

    // Intensidad

    float intensity = 0.15f + 0.85f * height;
    light_color = sun_col * intensity;
}

void Scene::build_from_loaded_data()
{
    // Terreno

    bool ok = terrain.build_from_heightmap(
        terrain_heightmap_path,
        terrain_grid_w, terrain_grid_h,
        terrain_size_x, terrain_size_z,
        terrain_max_height
    );

    SDL_Log("Terrain build: %s", ok ? "OK" : "FAILED");

    //Quad de rocas

    rock.create_unit_quad();

    // Skybox

    skybox.init(
        skybox_dir,
        sky_rt, sky_lf,
        sky_up, sky_dn,
        sky_ft, sky_bk
    );

    // Algunos logs para saber que esta cargando

    SDL_Log("HEIGHTMAP PATH: %s", terrain_heightmap_path.c_str());
    SDL_Log("DIFFUSE PATH:  %s", terrain_diffuse_path.c_str());
    SDL_Log("SKYBOX DIR:    %s", skybox_dir.c_str());
    SDL_Log("TREES COUNT:   %zu", rocks.size());

}
