/**
 * @file SceneLoader.hpp
 * @brief Declara la carga de escenas desde archivo
 */
#pragma once
#include <string>

class Scene;

namespace udit
{
    /**
     * @brief Lee un archivo .scene y rellena una instancia de Scene
     */
    bool load_scene_from_file(Scene& scene, const std::string& path);
}
