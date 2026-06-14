#pragma once

#include "Billboard.hpp"
#include "Camera.hpp"
#include "Mesh.hpp"
#include "Node.hpp"
#include "Skybox.hpp"
#include "Terrain.hpp"

#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

class Scene
{
public:
    struct RockInstance : public Node
    {
        explicit RockInstance(std::string texture_path);

        std::string texture;
        float terrain_offset_y = 0.f;
    };

    struct MeshInstance : public Node
    {
        MeshInstance(
            std::string model_path,
            std::string object_name,
            std::string texture_path
        );

        std::string model;
        std::string object;
        std::string texture;
        float terrain_offset_y = 0.f;
        Mesh* resource = nullptr;
    };

    Scene();

    void update(float dt);
    bool build_from_loaded_data();

    Node* find_node(const std::string& name);
    const Node* find_node(const std::string& name) const;

    Node* add_group(
        const std::string& name,
        Node& parent,
        const glm::vec3& position,
        const glm::vec3& rotation,
        const glm::vec3& scale
    );

    RockInstance* add_rock(
        const std::string& name,
        Node& parent,
        const std::string& texture,
        const glm::vec3& position,
        const glm::vec3& rotation,
        const glm::vec3& scale
    );

    MeshInstance* add_mesh(
        const std::string& name,
        Node& parent,
        const std::string& model,
        const std::string& object,
        const std::string& texture,
        const glm::vec3& position,
        const glm::vec3& rotation,
        const glm::vec3& scale
    );

    bool configure_node(
        Node& node,
        Node& parent,
        const glm::vec3& position,
        const glm::vec3& rotation,
        const glm::vec3& scale
    );

    void clear_rocks();
    void clear_meshes();

public:
    Node root;
    Camera& camera;
    Terrain& terrain;
    Node& rocks_root;

    Billboard rock;
    Skybox skybox;
    std::vector<RockInstance*> rocks;
    std::vector<MeshInstance*> meshes;
    std::unordered_map<std::string, std::unique_ptr<Mesh>> mesh_resources;

    // Parametros de la animacion del sol

    float sun_time = 0.f;
    float sun_speed = 0.5f;
    glm::vec3 sun_axis = glm::vec3(0.f, 0.f, 1.f);
    glm::vec3 sun_base_dir = glm::normalize(glm::vec3(-0.3f, -1.f, -0.2f));

    glm::vec3 light_dir = glm::vec3(-0.3f, -1.f, -0.2f);
    glm::vec3 light_color = glm::vec3(1.f);

    // Parametros del terreno cargados desde el archivo de escena

    std::string terrain_heightmap_path;
    std::string terrain_diffuse_path;
    unsigned terrain_grid_w = 256;
    unsigned terrain_grid_h = 256;
    float terrain_size_x = 200.f;
    float terrain_size_z = 200.f;
    float terrain_max_height = 35.f;

    // Parametros del skybox cargados desde el archivo de escena

    std::string skybox_dir;
    std::string sky_rt;
    std::string sky_lf;
    std::string sky_up;
    std::string sky_dn;
    std::string sky_ft;
    std::string sky_bk;

};
