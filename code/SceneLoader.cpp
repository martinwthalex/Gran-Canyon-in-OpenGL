#include "SceneLoader.hpp"
#include "Scene.hpp"
#include <SDL3/SDL.h>
#include <fstream>
#include <sstream>

static bool read_line_tokens(std::istream& in, std::vector<std::string>& tok)
{
    
    // Ya que en el archivo scene usamos titulos con # declaramos que no se hagan caso con un continue
    // Esta funcion lee los tokens del .scene
    tok.clear();
    std::string line;
    while (std::getline(in, line))
    {
        if (line.empty()) continue;
        if (line[0] == '#') continue;

        std::istringstream ss(line);
        std::string w;
        while (ss >> w) tok.push_back(w);
        if (!tok.empty()) return true;
    }
    return false;
}

namespace udit
{
    bool load_scene_from_file(Scene& scene, const std::string& path)
    {
        
        // Se carga la escena desde el path que se pasa por parametro
        
        std::ifstream f(path);

        if (!f.is_open())
        {
            SDL_Log("Cannot open scene file: %s", path.c_str());
            return false;
        }

        std::vector<std::string> t;

        while (read_line_tokens(f, t))
        {
            
            const std::string& key = t[0];

            if (key == "camera_pos" && t.size() == 4)
            {
                scene.camera.position = { std::stof(t[1]), std::stof(t[2]), std::stof(t[3]) };
            }
            else if (key == "camera_yaw" && t.size() == 2)
            {
                scene.camera.yaw = std::stof(t[1]);
            }
            else if (key == "camera_pitch" && t.size() == 2)
            {
                scene.camera.pitch = std::stof(t[1]);
            }
            else if (key == "light_dir" && t.size() == 4)
            {
                scene.light_dir = { std::stof(t[1]), std::stof(t[2]), std::stof(t[3]) };
            }
            else if (key == "light_color" && t.size() == 4)
            {
                scene.light_color = { std::stof(t[1]), std::stof(t[2]), std::stof(t[3]) };
            }
            else if (key == "terrain_heightmap" && t.size() == 2)
            {
                scene.terrain_heightmap_path = t[1];
            }
            else if (key == "terrain_diffuse" && t.size() == 2)
            {
                scene.terrain_diffuse_path = t[1];
            }
            else if (key == "terrain_grid" && t.size() == 3)
            {
                scene.terrain_grid_w = (unsigned)std::stoul(t[1]);
                scene.terrain_grid_h = (unsigned)std::stoul(t[2]);
            }
            else if (key == "terrain_size" && t.size() == 3)
            {
                scene.terrain_size_x = std::stof(t[1]);
                scene.terrain_size_z = std::stof(t[2]);
            }
            else if (key == "terrain_max_height" && t.size() == 2)
            {
                scene.terrain_max_height = std::stof(t[1]);
            }
            else if (key == "skybox_dir" && t.size() == 2)
            {
                scene.skybox_dir = t[1];
            }
            else if (key == "skybox_faces" && t.size() == 7)
            {
                scene.sky_rt = t[1]; scene.sky_lf = t[2];
                scene.sky_up = t[3]; scene.sky_dn = t[4];
                scene.sky_ft = t[5]; scene.sky_bk = t[6];
            }
            else if (key == "tree" && t.size() == 6)
            {
                Scene::TreeInstance inst;
                inst.texture = t[1];
                inst.pos = { std::stof(t[2]), std::stof(t[3]), std::stof(t[4]) };
                inst.scale = std::stof(t[5]);
                scene.rocks.push_back(inst);
            }
        }

        // Comprobamos que se ha cargado bien la escena

        SDL_Log("Scene loaded OK: %s", path.c_str());
        return true;
    }
}
