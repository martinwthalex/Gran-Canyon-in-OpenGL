#include "SceneLoader.hpp"
#include "Scene.hpp"

#include <SDL3/SDL.h>
#include <exception>
#include <fstream>
#include <sstream>
#include <vector>

static bool read_line_tokens(
    std::istream& input,
    std::vector<std::string>& tokens,
    unsigned& line_number)
{
    tokens.clear();
    std::string line;

    while (std::getline(input, line))
    {
        ++line_number;

        std::istringstream stream(line);
        std::string token;
        while (stream >> token)
        {
            if (!token.empty() && token[0] == '#')
                break;

            tokens.push_back(token);
        }

        if (!tokens.empty())
            return true;
    }

    return false;
}

static glm::vec3 read_vec3(const std::vector<std::string>& tokens, size_t offset)
{
    return glm::vec3(
        std::stof(tokens[offset]),
        std::stof(tokens[offset + 1]),
        std::stof(tokens[offset + 2])
    );
}

static bool has_required_scene_data(
    const Scene& scene,
    bool camera_node_loaded,
    bool terrain_node_loaded)
{
    const Scene::TerrainSettings& terrain = scene.terrain_settings();
    const bool terrain_data =
        !terrain.heightmap_path.empty() &&
        !terrain.diffuse_path.empty() &&
        terrain.grid_w >= 2 &&
        terrain.grid_h >= 2 &&
        terrain.size_x > 0.f &&
        terrain.size_z > 0.f;

    const Scene::SkyboxSettings& skybox = scene.skybox_settings();
    const bool skybox_data =
        !skybox.dir.empty() &&
        !skybox.right.empty() &&
        !skybox.left.empty() &&
        !skybox.top.empty() &&
        !skybox.bottom.empty() &&
        !skybox.front.empty() &&
        !skybox.back.empty();

    return camera_node_loaded && terrain_node_loaded && terrain_data && skybox_data;
}

static bool log_scene_error(unsigned line_number, const std::string& message)
{
    SDL_Log("Scene error at line %u: %s", line_number, message.c_str());
    return false;
}

namespace udit
{
    bool load_scene_from_file(Scene& scene, const std::string& path)
    {
        std::ifstream file(path);
        if (!file.is_open())
        {
            SDL_Log("Cannot open scene file: %s", path.c_str());
            return false;
        }

        scene.clear_rocks();
        scene.clear_meshes();

        std::vector<std::string> tokens;
        unsigned line_number = 0;
        bool camera_node_loaded = false;
        bool terrain_node_loaded = false;
        bool rocks_node_loaded = false;
        Scene::TerrainSettings terrain_settings;
        Scene::SkyboxSettings skybox_settings;
        Scene::MaterialSettings terrain_material;
        Scene::MaterialSettings mesh_material = scene.mesh_material();
        Scene::FogSettings fog_settings = scene.fog_settings();
        glm::vec3 light_direction = scene.light_direction();
        glm::vec3 light_color = scene.light_color_value();

        try
        {
            while (read_line_tokens(file, tokens, line_number))
            {
                const std::string& key = tokens[0];

                if (key == "node" && tokens.size() == 12)
                {
                    const std::string& name = tokens[1];
                    Node* parent = scene.find_node(tokens[2]);
                    if (!parent)
                        return log_scene_error(line_number, "Unknown parent node");

                    const glm::vec3 position = read_vec3(tokens, 3);
                    const glm::vec3 rotation = read_vec3(tokens, 6);
                    const glm::vec3 scale = read_vec3(tokens, 9);

                    Node* existing_node = scene.find_node(name);
                    if (existing_node)
                    {
                        if (existing_node != &scene.rocks_root() || rocks_node_loaded)
                            return log_scene_error(line_number, "Duplicated node name");

                        if (!scene.configure_node(
                            *existing_node,
                            *parent,
                            position,
                            rotation,
                            scale))
                        {
                            return log_scene_error(line_number, "Invalid node hierarchy");
                        }

                        rocks_node_loaded = true;
                    }
                    else if (!scene.add_group(name, *parent, position, rotation, scale))
                    {
                        return log_scene_error(line_number, "Could not create node");
                    }
                }
                else if (key == "camera" && tokens.size() == 8)
                {
                    if (tokens[1] != scene.camera().get_name() || camera_node_loaded)
                        return log_scene_error(line_number, "Invalid camera node");

                    Node* parent = scene.find_node(tokens[2]);
                    if (!parent)
                        return log_scene_error(line_number, "Unknown camera parent");

                    const glm::vec3 position = read_vec3(tokens, 3);
                    if (!scene.configure_node(
                        scene.camera(),
                        *parent,
                        position,
                        glm::vec3(0.f),
                        glm::vec3(1.f)))
                    {
                        return log_scene_error(line_number, "Invalid camera hierarchy");
                    }

                    scene.camera().set_yaw(std::stof(tokens[6]));
                    scene.camera().set_pitch(std::stof(tokens[7]));
                    camera_node_loaded = true;
                }
                else if (key == "terrain" && tokens.size() == 12)
                {
                    if (tokens[1] != scene.terrain().get_name() || terrain_node_loaded)
                        return log_scene_error(line_number, "Invalid terrain node");

                    Node* parent = scene.find_node(tokens[2]);
                    if (!parent)
                        return log_scene_error(line_number, "Unknown terrain parent");

                    if (!scene.configure_node(
                        scene.terrain(),
                        *parent,
                        read_vec3(tokens, 3),
                        read_vec3(tokens, 6),
                        read_vec3(tokens, 9)))
                    {
                        return log_scene_error(line_number, "Invalid terrain hierarchy");
                    }

                    terrain_node_loaded = true;
                }
                else if (key == "rock" && tokens.size() == 13)
                {
                    Node* parent = scene.find_node(tokens[2]);
                    if (!parent)
                        return log_scene_error(line_number, "Unknown rock parent");

                    if (!scene.add_rock(
                        tokens[1],
                        *parent,
                        tokens[3],
                        read_vec3(tokens, 4),
                        read_vec3(tokens, 7),
                        read_vec3(tokens, 10)))
                    {
                        return log_scene_error(line_number, "Duplicated rock node");
                    }
                }
                else if (key == "mesh" && tokens.size() == 15)
                {
                    Node* parent = scene.find_node(tokens[2]);
                    if (!parent)
                        return log_scene_error(line_number, "Unknown mesh parent");

                    if (!scene.add_mesh(
                        tokens[1],
                        *parent,
                        tokens[3],
                        tokens[4] == "-" ? "" : tokens[4],
                        tokens[5],
                        read_vec3(tokens, 6),
                        read_vec3(tokens, 9),
                        read_vec3(tokens, 12)))
                    {
                        return log_scene_error(line_number, "Duplicated mesh node");
                    }
                }
                else if (key == "light_dir" && tokens.size() == 4)
                {
                    light_direction = read_vec3(tokens, 1);
                }
                else if (key == "light_color" && tokens.size() == 4)
                {
                    light_color = read_vec3(tokens, 1);
                }
                else if (key == "terrain_heightmap" && tokens.size() == 2)
                {
                    terrain_settings.heightmap_path = tokens[1];
                }
                else if (key == "terrain_diffuse" && tokens.size() == 2)
                {
                    terrain_settings.diffuse_path = tokens[1];
                }
                else if (key == "terrain_grid" && tokens.size() == 3)
                {
                    terrain_settings.grid_w = (unsigned)std::stoul(tokens[1]);
                    terrain_settings.grid_h = (unsigned)std::stoul(tokens[2]);
                }
                else if (key == "terrain_size" && tokens.size() == 3)
                {
                    terrain_settings.size_x = std::stof(tokens[1]);
                    terrain_settings.size_z = std::stof(tokens[2]);
                }
                else if (key == "terrain_max_height" && tokens.size() == 2)
                {
                    terrain_settings.max_height = std::stof(tokens[1]);
                }
                else if (key == "skybox_dir" && tokens.size() == 2)
                {
                    skybox_settings.dir = tokens[1];
                }
                else if (key == "skybox_faces" && tokens.size() == 7)
                {
                    skybox_settings.right = tokens[1];
                    skybox_settings.left = tokens[2];
                    skybox_settings.top = tokens[3];
                    skybox_settings.bottom = tokens[4];
                    skybox_settings.front = tokens[5];
                    skybox_settings.back = tokens[6];
                }
                else if (key == "material" && tokens.size() == 5)
                {
                    // Permite ajustar la respuesta de luz desde el archivo scene

                    Scene::MaterialSettings material;
                    material.ambient = std::stof(tokens[2]);
                    material.specular_strength = std::stof(tokens[3]);
                    material.shininess = std::stof(tokens[4]);

                    if (
                        material.ambient < 0.f ||
                        material.specular_strength < 0.f ||
                        material.shininess <= 0.f)
                    {
                        return log_scene_error(line_number, "Invalid material values");
                    }

                    if (tokens[1] == "terrain")
                        terrain_material = material;
                    else if (tokens[1] == "mesh")
                        mesh_material = material;
                    else
                        return log_scene_error(line_number, "Unknown material target");
                }
                else if (key == "fog" && tokens.size() == 7)
                {
                    // Define una niebla atmosferica simple para objetos visibles

                    fog_settings.enabled = std::stoi(tokens[1]) != 0;
                    fog_settings.color = read_vec3(tokens, 2);
                    fog_settings.start = std::stof(tokens[5]);
                    fog_settings.end = std::stof(tokens[6]);

                    if (fog_settings.end <= fog_settings.start)
                        return log_scene_error(line_number, "Invalid fog range");
                }
                else
                {
                    return log_scene_error(line_number, "Unknown or invalid scene entry");
                }
            }
        }
        catch (const std::exception& error)
        {
            return log_scene_error(line_number, error.what());
        }

        scene.set_light(light_direction, light_color);
        scene.set_terrain_settings(terrain_settings);
        scene.set_skybox_settings(skybox_settings);
        scene.set_terrain_material(terrain_material);
        scene.set_mesh_material(mesh_material);
        scene.set_fog_settings(fog_settings);

        if (!has_required_scene_data(
            scene,
            camera_node_loaded,
            terrain_node_loaded))
        {
            SDL_Log("Scene file is missing required nodes or resources");
            return false;
        }

        SDL_Log("Scene loaded OK: %s", path.c_str());
        return true;
    }
}
