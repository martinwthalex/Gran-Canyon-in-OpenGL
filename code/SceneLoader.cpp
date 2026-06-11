#include "SceneLoader.hpp"
#include "Scene.hpp"

#include <SDL3/SDL.h>
#include <exception>
#include <fstream>
#include <sstream>
#include <vector>

static bool read_line_tokens(std::istream& input, std::vector<std::string>& tokens)
{
    tokens.clear();
    std::string line;

    while (std::getline(input, line))
    {
        if (line.empty() || line[0] == '#')
            continue;

        std::istringstream stream(line);
        std::string token;
        while (stream >> token)
            tokens.push_back(token);

        if (!tokens.empty())
            return true;
    }

    return false;
}

static bool has_required_scene_data(const Scene& scene)
{
    const bool terrain_data =
        !scene.terrain_heightmap_path.empty() &&
        !scene.terrain_diffuse_path.empty() &&
        scene.terrain_grid_w >= 2 &&
        scene.terrain_grid_h >= 2 &&
        scene.terrain_size_x > 0.f &&
        scene.terrain_size_z > 0.f;

    const bool skybox_data =
        !scene.skybox_dir.empty() &&
        !scene.sky_rt.empty() &&
        !scene.sky_lf.empty() &&
        !scene.sky_up.empty() &&
        !scene.sky_dn.empty() &&
        !scene.sky_ft.empty() &&
        !scene.sky_bk.empty();

    return terrain_data && skybox_data;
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
        std::vector<std::string> tokens;

        try
        {
            while (read_line_tokens(file, tokens))
            {
                const std::string& key = tokens[0];

                if (key == "camera_pos" && tokens.size() == 4)
                {
                    scene.camera.position = {
                        std::stof(tokens[1]),
                        std::stof(tokens[2]),
                        std::stof(tokens[3])
                    };
                }
                else if (key == "camera_yaw" && tokens.size() == 2)
                {
                    scene.camera.set_yaw(std::stof(tokens[1]));
                }
                else if (key == "camera_pitch" && tokens.size() == 2)
                {
                    scene.camera.set_pitch(std::stof(tokens[1]));
                }
                else if (key == "light_dir" && tokens.size() == 4)
                {
                    scene.light_dir = {
                        std::stof(tokens[1]),
                        std::stof(tokens[2]),
                        std::stof(tokens[3])
                    };
                }
                else if (key == "light_color" && tokens.size() == 4)
                {
                    scene.light_color = {
                        std::stof(tokens[1]),
                        std::stof(tokens[2]),
                        std::stof(tokens[3])
                    };
                }
                else if (key == "terrain_heightmap" && tokens.size() == 2)
                {
                    scene.terrain_heightmap_path = tokens[1];
                }
                else if (key == "terrain_diffuse" && tokens.size() == 2)
                {
                    scene.terrain_diffuse_path = tokens[1];
                }
                else if (key == "terrain_grid" && tokens.size() == 3)
                {
                    scene.terrain_grid_w = (unsigned)std::stoul(tokens[1]);
                    scene.terrain_grid_h = (unsigned)std::stoul(tokens[2]);
                }
                else if (key == "terrain_size" && tokens.size() == 3)
                {
                    scene.terrain_size_x = std::stof(tokens[1]);
                    scene.terrain_size_z = std::stof(tokens[2]);
                }
                else if (key == "terrain_max_height" && tokens.size() == 2)
                {
                    scene.terrain_max_height = std::stof(tokens[1]);
                }
                else if (key == "skybox_dir" && tokens.size() == 2)
                {
                    scene.skybox_dir = tokens[1];
                }
                else if (key == "skybox_faces" && tokens.size() == 7)
                {
                    scene.sky_rt = tokens[1];
                    scene.sky_lf = tokens[2];
                    scene.sky_up = tokens[3];
                    scene.sky_dn = tokens[4];
                    scene.sky_ft = tokens[5];
                    scene.sky_bk = tokens[6];
                }
                else if ((key == "rock" || key == "tree") && tokens.size() == 6)
                {
                    const glm::vec3 position(
                        std::stof(tokens[2]),
                        std::stof(tokens[3]),
                        std::stof(tokens[4])
                    );
                    scene.add_rock(tokens[1], position, std::stof(tokens[5]));
                }
                else
                {
                    SDL_Log("Unknown or invalid scene entry: %s", key.c_str());
                    return false;
                }
            }
        }
        catch (const std::exception& error)
        {
            SDL_Log("Invalid scene value: %s", error.what());
            return false;
        }

        if (!has_required_scene_data(scene))
        {
            SDL_Log("Scene file is missing required terrain or skybox data");
            return false;
        }

        SDL_Log("Scene loaded OK: %s", path.c_str());
        return true;
    }
}
