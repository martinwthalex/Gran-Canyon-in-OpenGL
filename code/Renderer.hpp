#pragma once
#include <glad/gl.h>
#include "Scene.hpp"
#include "PostProcess.hpp"
#include <string>
#include <unordered_map>
#include <vector>

class Renderer
{
public:
    ~Renderer();

    Renderer() = default;
    Renderer(const Renderer&) = delete;
    Renderer& operator=(const Renderer&) = delete;
    
    // Se inicializa lo que se va a renderizar
    
    void init(int width, int height);
    void render(const Scene& scene, float aspect);
    void resize(int w, int h);

    // Tras obtener el archivo de escena se cargan texturas, heightmaps, skybox,etc

    bool load_from_scene(const Scene& scene);

private:
    struct MeshDraw
    {
        const Mesh* resource = nullptr;
        glm::mat4 model{ 1.f };
        GLuint texture = 0;
    };

    struct TransparentDraw
    {
        glm::mat4 model{ 1.f };
        GLuint texture = 0;
        float distance_squared = 0.f;
    };

    
    // TERRENO
    
    GLuint program_ = 0;
    GLint  locModel_ = -1;
    GLint  locNormalMatrix_ = -1;
    GLint  locView_ = -1;
    GLint  locProj_ = -1;
    GLint  t_locDiffuse_ = -1;
    GLint  t_locAmbient_ = -1;
    GLint  t_locSpecularStrength_ = -1;
    GLint  t_locShininess_ = -1;
    GLint  t_locFogColor_ = -1;
    GLint  t_locFogStart_ = -1;
    GLint  t_locFogEnd_ = -1;
    GLint  t_locFogEnabled_ = -1;
    GLuint terrain_tex_ = 0;

    // Iluminacion

    GLint t_locLightDir_ = -1;
    GLint t_locLightColor_ = -1;
    GLint t_locCameraPos_ = -1;

    // Mallas 3D

    GLuint mesh_program_ = 0;
    GLint m_locModel_ = -1;
    GLint m_locNormalMatrix_ = -1;
    GLint m_locView_ = -1;
    GLint m_locProj_ = -1;
    GLint m_locDiffuse_ = -1;
    GLint m_locLightDir_ = -1;
    GLint m_locLightColor_ = -1;
    GLint m_locCameraPos_ = -1;
    GLint m_locAmbient_ = -1;
    GLint m_locSpecularStrength_ = -1;
    GLint m_locShininess_ = -1;
    GLint m_locFogColor_ = -1;
    GLint m_locFogStart_ = -1;
    GLint m_locFogEnd_ = -1;
    GLint m_locFogEnabled_ = -1;
    std::unordered_map<std::string, GLuint> mesh_textures_;
    std::vector<MeshDraw> visible_meshes_;

    // Rocas (vegetacion)

    GLuint veg_program_ = 0;
    GLint  v_locModel_ = -1;
    GLint  v_locView_ = -1;
    GLint  v_locProj_ = -1;
    GLint  v_locDiffuse_ = -1;
    GLint  v_locCameraPos_ = -1;
    GLint  v_locFogColor_ = -1;
    GLint  v_locFogStart_ = -1;
    GLint  v_locFogEnd_ = -1;
    GLint  v_locFogEnabled_ = -1;
    std::unordered_map<std::string, GLuint> vegetation_textures_;
    std::vector<TransparentDraw> transparent_rocks_;

    // SKYBOX

    GLuint sky_program_ = 0;
    GLint  s_locView_ = -1;
    GLint  s_locProj_ = -1;
    GLint  s_locSkybox_ = -1;

    //postProcess

    GLuint post_program_ = 0;
    GLint  p_locScene_ = -1;
    GLint  p_locGamma_ = -1;
    GLint  p_locVig_ = -1;

    PostProcess post_;
};
