#pragma once
#include <string>

class Scene;

namespace udit
{
    bool load_scene_from_file(Scene& scene, const std::string& path);
}
