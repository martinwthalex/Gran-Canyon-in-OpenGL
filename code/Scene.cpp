#include "Scene.hpp"

#include <SDL3/SDL.h>
#include <gtc/matrix_transform.hpp>
#include <cmath>
#include <utility>

Scene::RockInstance::RockInstance(std::string texture_path)
    : texture(std::move(texture_path))
{
}

Scene::Scene()
    : camera(*root.add_child<Camera>()),
      terrain(*root.add_child<Terrain>()),
      rocks_root(*root.add_child<Node>())
{
}

Scene::RockInstance& Scene::add_rock(
    const std::string& texture,
    const glm::vec3& rock_position,
    float rock_scale)
{
    RockInstance* instance = rocks_root.add_child<RockInstance>(texture);
    instance->position = rock_position;
    instance->scale = glm::vec3(rock_scale);
    instance->terrain_offset_y = rock_position.y;
    rocks.push_back(instance);
    return *instance;
}

void Scene::clear_rocks()
{
    rocks.clear();
    rocks_root.clear_children();
}

void Scene::update(float dt)
{
    time += dt;
    sun_time += dt;

    const float angle = sun_time * sun_speed;
    glm::mat4 rotation_matrix(1.f);
    rotation_matrix = glm::rotate(rotation_matrix, angle, sun_axis);

    const glm::vec3 rotated_direction =
        glm::vec3(rotation_matrix * glm::vec4(sun_base_dir, 0.f));
    light_dir = glm::normalize(rotated_direction);

    const float height = glm::clamp(-light_dir.y, 0.f, 1.f);
    const glm::vec3 warm_color(1.f, 0.55f, 0.25f);
    const glm::vec3 white_color(1.f);
    const glm::vec3 sun_color = glm::mix(warm_color, white_color, height);
    const float intensity = 0.15f + 0.85f * height;
    light_color = sun_color * intensity;

    const glm::vec3 camera_position = camera.get_world_position();
    for (RockInstance* instance : rocks)
    {
        const glm::vec3 direction = camera_position - instance->get_world_position();
        instance->rotation.y = glm::degrees(std::atan2(direction.x, direction.z));
    }
}

void Scene::build_from_loaded_data()
{
    // Construye los recursos graficos despues de cargar todos los datos

    const bool terrain_loaded = terrain.build_from_heightmap(
        terrain_heightmap_path,
        terrain_grid_w,
        terrain_grid_h,
        terrain_size_x,
        terrain_size_z,
        terrain_max_height
    );

    SDL_Log("Terrain build: %s", terrain_loaded ? "OK" : "FAILED");

    if (terrain_loaded)
    {
        for (RockInstance* instance : rocks)
        {
            instance->position.y =
                terrain.get_height_at(instance->position.x, instance->position.z) +
                instance->terrain_offset_y;
        }
    }

    rock.create_unit_quad();

    const bool skybox_loaded = skybox.init(
        skybox_dir,
        sky_rt,
        sky_lf,
        sky_up,
        sky_dn,
        sky_ft,
        sky_bk
    );

    SDL_Log("Skybox build: %s", skybox_loaded ? "OK" : "FAILED");
    SDL_Log("HEIGHTMAP PATH: %s", terrain_heightmap_path.c_str());
    SDL_Log("DIFFUSE PATH:  %s", terrain_diffuse_path.c_str());
    SDL_Log("SKYBOX DIR:    %s", skybox_dir.c_str());
    SDL_Log("ROCKS COUNT:   %zu", rocks.size());
}
