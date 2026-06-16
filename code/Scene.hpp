/**
 * @file Scene.hpp
 * @brief Declara el contenedor principal de la escena
 */
#pragma once

#include "Billboard.hpp"
#include "Camera.hpp"
#include "Light.hpp"
#include "Material.hpp"
#include "Mesh.hpp"
#include "Node.hpp"
#include "Skybox.hpp"
#include "Terrain.hpp"

#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

/**
 * @brief Agrupa los nodos, recursos y parametros globales de la escena
 *
 * La escena encapsula sus datos internos y expone solo las consultas necesarias
 * para carga, actualizacion y renderizado.
 */
class Scene
{
public:
    /**
     * @brief Parametros de niebla usados por los shaders visibles
     */
    struct FogSettings
    {
        bool enabled = false;
        glm::vec3 color{ 0.72f, 0.68f, 0.58f };
        float start = 45.f;
        float end = 180.f;
    };

    /**
     * @brief Parametros necesarios para construir el terreno
     */
    struct TerrainSettings
    {
        std::string heightmap_path;
        std::string diffuse_path;
        unsigned grid_w = 256;
        unsigned grid_h = 256;
        float size_x = 200.f;
        float size_z = 200.f;
        float max_height = 35.f;
    };

    /**
     * @brief Rutas y nombres de archivo del cubemap de la escena
     */
    struct SkyboxSettings
    {
        std::string dir;
        std::string right;
        std::string left;
        std::string top;
        std::string bottom;
        std::string front;
        std::string back;
    };

    /**
     * @brief Instancia de billboard colocada sobre el terreno
     */
    struct RockInstance : public Node
    {
        explicit RockInstance(std::string texture_path);

        std::string texture;
        float terrain_offset_y = 0.f;
    };

    /**
     * @brief Instancia de malla 3D con recurso compartido
     */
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

    /**
     * @brief Actualiza luz y billboards dependientes de la camara
     */
    void update(float dt);

    /**
     * @brief Construye recursos GPU despues de cargar el archivo de escena
     */
    bool build_from_loaded_data();

    Camera& camera();
    const Camera& camera() const;
    Terrain& terrain();
    const Terrain& terrain() const;
    Node& rocks_root();
    Billboard& rock_billboard();
    const Billboard& rock_billboard() const;
    const Skybox& skybox() const;

    const std::vector<RockInstance*>& rocks() const;
    const std::vector<MeshInstance*>& meshes() const;
    const TerrainSettings& terrain_settings() const;
    const SkyboxSettings& skybox_settings() const;
    const Material& terrain_material() const;
    const Material& mesh_material() const;
    const FogSettings& fog_settings() const;
    const Light& light() const;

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

    void set_light(
        const glm::vec3& direction,
        const glm::vec3& color
    );

    void set_terrain_settings(const TerrainSettings& settings);
    void set_skybox_settings(const SkyboxSettings& settings);
    void set_terrain_material(const Material& material);
    void set_mesh_material(const Material& material);
    void set_fog_settings(const FogSettings& fog);

private:
    Node root_;
    Camera& camera_;
    Terrain& terrain_;
    Node& rocks_root_;

    Billboard rock_;
    Skybox skybox_;
    std::vector<RockInstance*> rocks_;
    std::vector<MeshInstance*> meshes_;
    std::unordered_map<std::string, std::unique_ptr<Mesh>> mesh_resources_;

    Light light_;
    TerrainSettings terrain_settings_;
    SkyboxSettings skybox_settings_;
    Material terrain_material_;
    Material mesh_material_{ 0.18f, 0.2f, 16.f };
    FogSettings fog_settings_;

};
