#include "Scene.hpp"

#include <SDL3/SDL.h>
#include <gtc/matrix_transform.hpp>
#include <cmath>
#include <utility>

Scene::RockInstance::RockInstance(std::string texture_path)
    : texture(std::move(texture_path))
{
}

Scene::MeshInstance::MeshInstance(
    std::string model_path,
    std::string object_name,
    std::string texture_path)
    : model(std::move(model_path)),
      object(std::move(object_name)),
      texture(std::move(texture_path))
{
}

Scene::Scene()
    : camera_(*root_.add_child<Camera>()),
      terrain_(*root_.add_child<Terrain>()),
      rocks_root_(*root_.add_child<Node>())
{
    root_.set_name("root");
    camera_.set_name("camera");
    terrain_.set_name("terrain");
    rocks_root_.set_name("rocks");
}

Camera& Scene::camera()
{
    return camera_;
}

const Camera& Scene::camera() const
{
    return camera_;
}

Terrain& Scene::terrain()
{
    return terrain_;
}

const Terrain& Scene::terrain() const
{
    return terrain_;
}

Node& Scene::rocks_root()
{
    return rocks_root_;
}

Billboard& Scene::rock_billboard()
{
    return rock_;
}

const Billboard& Scene::rock_billboard() const
{
    return rock_;
}

const Skybox& Scene::skybox() const
{
    return skybox_;
}

const std::vector<Scene::RockInstance*>& Scene::rocks() const
{
    return rocks_;
}

const std::vector<Scene::MeshInstance*>& Scene::meshes() const
{
    return meshes_;
}

const Scene::TerrainSettings& Scene::terrain_settings() const
{
    return terrain_settings_;
}

const Scene::SkyboxSettings& Scene::skybox_settings() const
{
    return skybox_settings_;
}

const Scene::MaterialSettings& Scene::terrain_material() const
{
    return terrain_material_;
}

const Scene::MaterialSettings& Scene::mesh_material() const
{
    return mesh_material_;
}

const Scene::FogSettings& Scene::fog_settings() const
{
    return fog_settings_;
}

const glm::vec3& Scene::light_direction() const
{
    return light_dir_;
}

const glm::vec3& Scene::light_color_value() const
{
    return light_color_;
}

void Scene::set_light(
    const glm::vec3& direction,
    const glm::vec3& color)
{
    light_dir_ = direction;
    light_color_ = color;
}

void Scene::set_terrain_settings(const TerrainSettings& settings)
{
    terrain_settings_ = settings;
}

void Scene::set_skybox_settings(const SkyboxSettings& settings)
{
    skybox_settings_ = settings;
}

void Scene::set_terrain_material(const MaterialSettings& material)
{
    terrain_material_ = material;
}

void Scene::set_mesh_material(const MaterialSettings& material)
{
    mesh_material_ = material;
}

void Scene::set_fog_settings(const FogSettings& fog)
{
    fog_settings_ = fog;
}

Node* Scene::find_node(const std::string& name)
{
    return root_.find_node(name);
}

const Node* Scene::find_node(const std::string& name) const
{
    return root_.find_node(name);
}

bool Scene::configure_node(
    Node& node,
    Node& parent,
    const glm::vec3& node_position,
    const glm::vec3& node_rotation,
    const glm::vec3& node_scale)
{
    if (&node != &root_ && !node.set_parent(parent))
        return false;

    node.position = node_position;
    node.rotation = node_rotation;
    node.scale = node_scale;
    return true;
}

Node* Scene::add_group(
    const std::string& name,
    Node& parent,
    const glm::vec3& node_position,
    const glm::vec3& node_rotation,
    const glm::vec3& node_scale)
{
    if (find_node(name))
        return nullptr;

    Node* group = parent.add_child<Node>();
    group->set_name(name);
    group->position = node_position;
    group->rotation = node_rotation;
    group->scale = node_scale;
    return group;
}

Scene::RockInstance* Scene::add_rock(
    const std::string& name,
    Node& parent,
    const std::string& texture,
    const glm::vec3& rock_position,
    const glm::vec3& rock_rotation,
    const glm::vec3& rock_scale)
{
    if (find_node(name))
        return nullptr;

    RockInstance* instance = parent.add_child<RockInstance>(texture);
    instance->set_name(name);
    instance->position = rock_position;
    instance->rotation = rock_rotation;
    instance->scale = rock_scale;
    instance->terrain_offset_y = rock_position.y;
    rocks_.push_back(instance);
    return instance;
}

Scene::MeshInstance* Scene::add_mesh(
    const std::string& name,
    Node& parent,
    const std::string& model,
    const std::string& object,
    const std::string& texture,
    const glm::vec3& mesh_position,
    const glm::vec3& mesh_rotation,
    const glm::vec3& mesh_scale)
{
    if (find_node(name))
        return nullptr;

    MeshInstance* instance =
        parent.add_child<MeshInstance>(model, object, texture);
    instance->set_name(name);
    instance->position = mesh_position;
    instance->rotation = mesh_rotation;
    instance->scale = mesh_scale;
    instance->terrain_offset_y = mesh_position.y;
    meshes_.push_back(instance);
    return instance;
}

void Scene::clear_rocks()
{
    for (RockInstance* instance : rocks_)
    {
        Node* parent = instance->get_parent();
        if (parent)
            parent->remove_child(instance);
    }

    rocks_.clear();
}

void Scene::clear_meshes()
{
    for (MeshInstance* instance : meshes_)
    {
        Node* parent = instance->get_parent();
        if (parent)
            parent->remove_child(instance);
    }

    meshes_.clear();
    mesh_resources_.clear();
}

void Scene::update(float dt)
{
    sun_time_ += dt;

    const float angle = sun_time_ * sun_speed_;
    glm::mat4 rotation_matrix(1.f);
    rotation_matrix = glm::rotate(rotation_matrix, angle, sun_axis_);

    const glm::vec3 rotated_direction =
        glm::vec3(rotation_matrix * glm::vec4(sun_base_dir_, 0.f));
    light_dir_ = glm::normalize(rotated_direction);

    const float height = glm::clamp(-light_dir_.y, 0.f, 1.f);
    const glm::vec3 warm_color(1.f, 0.55f, 0.25f);
    const glm::vec3 white_color(1.f);
    const glm::vec3 sun_color = glm::mix(warm_color, white_color, height);
    const float intensity = 0.15f + 0.85f * height;
    light_color_ = sun_color * intensity;

    const glm::vec3 camera_position = camera_.get_world_position();
    for (RockInstance* instance : rocks_)
    {
        glm::vec3 camera_in_parent = camera_position;
        const Node* parent = instance->get_parent();
        if (parent)
        {
            camera_in_parent = glm::vec3(
                glm::inverse(parent->get_uniform_matrix()) *
                glm::vec4(camera_position, 1.f)
            );
        }

        const glm::vec3 direction = camera_in_parent - instance->position;
        instance->rotation.y = glm::degrees(std::atan2(direction.x, direction.z));
    }
}

bool Scene::build_from_loaded_data()
{
    // Construye los recursos graficos despues de cargar todos los datos

    const bool terrain_loaded = terrain_.build_from_heightmap(
        terrain_settings_.heightmap_path,
        terrain_settings_.grid_w,
        terrain_settings_.grid_h,
        terrain_settings_.size_x,
        terrain_settings_.size_z,
        terrain_settings_.max_height
    );

    SDL_Log("Terrain build: %s", terrain_loaded ? "OK" : "FAILED");

    bool meshes_loaded = true;
    if (terrain_loaded)
    {
        const glm::mat4 terrain_matrix = terrain_.get_uniform_matrix();
        const glm::mat4 inverse_terrain_matrix = glm::inverse(terrain_matrix);

        const auto place_on_terrain =
            [this, &terrain_matrix, &inverse_terrain_matrix](
                Node& node,
                float terrain_offset_y)
        {
            glm::vec3 terrain_position = glm::vec3(
                inverse_terrain_matrix *
                glm::vec4(node.get_world_position(), 1.f)
            );

            terrain_position.y =
                terrain_.get_height_at(terrain_position.x, terrain_position.z) +
                terrain_offset_y;

            node.set_world_position(
                glm::vec3(terrain_matrix * glm::vec4(terrain_position, 1.f))
            );
        };

        for (RockInstance* instance : rocks_)
            place_on_terrain(*instance, instance->terrain_offset_y);

        for (MeshInstance* instance : meshes_)
            place_on_terrain(*instance, instance->terrain_offset_y);
    }

    mesh_resources_.reserve(meshes_.size());
    for (MeshInstance* instance : meshes_)
    {
        const std::string resource_key =
            instance->model + '\n' + instance->object;
        auto resource = mesh_resources_.find(resource_key);

        if (resource == mesh_resources_.end())
        {
            auto loaded_mesh = std::make_unique<Mesh>();
            const bool mesh_loaded =
                loaded_mesh->load_from_obj(instance->model, instance->object);
            meshes_loaded = meshes_loaded && mesh_loaded;

            if (mesh_loaded)
            {
                resource = mesh_resources_.emplace(
                    resource_key,
                    std::move(loaded_mesh)
                ).first;
            }

            SDL_Log(
                "Mesh resource %s: %s",
                instance->model.c_str(),
                mesh_loaded ? "OK" : "FAILED"
            );
        }

        if (resource != mesh_resources_.end())
            instance->resource = resource->second.get();

        const bool instance_loaded = instance->resource != nullptr;
        meshes_loaded = meshes_loaded && instance_loaded;
        SDL_Log(
            "Mesh build %s: %s",
            instance->get_name().c_str(),
            instance_loaded ? "OK" : "FAILED"
        );
    }

    rock_.create_unit_quad();

    const bool skybox_loaded = skybox_.init(
        skybox_settings_.dir,
        skybox_settings_.right,
        skybox_settings_.left,
        skybox_settings_.top,
        skybox_settings_.bottom,
        skybox_settings_.front,
        skybox_settings_.back
    );

    SDL_Log("Skybox build: %s", skybox_loaded ? "OK" : "FAILED");
    SDL_Log("HEIGHTMAP PATH: %s", terrain_settings_.heightmap_path.c_str());
    SDL_Log("DIFFUSE PATH:  %s", terrain_settings_.diffuse_path.c_str());
    SDL_Log("SKYBOX DIR:    %s", skybox_settings_.dir.c_str());
    SDL_Log("ROCKS COUNT:   %zu", rocks_.size());
    SDL_Log("MESHES COUNT:  %zu", meshes_.size());
    SDL_Log("MESH RESOURCES: %zu", mesh_resources_.size());

    const float light_length = glm::length(light_dir_);
    if (light_length > 0.f)
        sun_base_dir_ = light_dir_ / light_length;

    return terrain_loaded && meshes_loaded && skybox_loaded;
}
