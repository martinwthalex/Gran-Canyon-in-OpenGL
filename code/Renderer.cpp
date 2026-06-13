#include "Renderer.hpp"
#include "opengl-recipes.hpp"

#include <SDL3/SDL.h>
#include <algorithm>
#include <fstream>
#include <sstream>

#include <glm.hpp>

static std::string read_text_file(const std::string& path)
{
    
    std::ifstream file(path, std::ios::in);

    if (!file.is_open())
    {
        SDL_Log("Cannot open file: %s", path.c_str());
        return {};
    }

    std::ostringstream ss;
    ss << file.rdbuf();
    return ss.str();
}

Renderer::~Renderer()
{
    if (terrain_tex_) glDeleteTextures(1, &terrain_tex_);

    for (const auto& texture : vegetation_textures_)
    {
        if (texture.second) glDeleteTextures(1, &texture.second);
    }

    for (const auto& texture : mesh_textures_)
    {
        if (texture.second) glDeleteTextures(1, &texture.second);
    }

    if (program_) glDeleteProgram(program_);
    if (mesh_program_) glDeleteProgram(mesh_program_);
    if (veg_program_) glDeleteProgram(veg_program_);
    if (sky_program_) glDeleteProgram(sky_program_);
    if (post_program_) glDeleteProgram(post_program_);
}

void Renderer::init(int width, int height)
{
    glEnable(GL_TEXTURE_CUBE_MAP_SEAMLESS);
    
    const std::string vert = read_text_file("shaders/terrain.vert");
    const std::string frag = read_text_file("shaders/terrain.frag");

    const std::string mesh_vert = read_text_file("shaders/mesh.vert");
    const std::string mesh_frag = read_text_file("shaders/mesh.frag");

    const std::string veg_vert = read_text_file("shaders/vegetation.vert");
    const std::string veg_frag = read_text_file("shaders/vegetation.frag");

    const std::string svert = read_text_file("shaders/skybox.vert");
    const std::string sfrag = read_text_file("shaders/skybox.frag");

    // Carga los shaders de postproceso

    const std::string pvert = read_text_file("shaders/post.vert");
    const std::string pfrag = read_text_file("shaders/post.frag");
    post_program_ = udit::compile_shaders(pvert, pfrag);
    
    program_ = udit::compile_shaders(vert, frag);
    mesh_program_ = udit::compile_shaders(mesh_vert, mesh_frag);
    veg_program_ = udit::compile_shaders(veg_vert, veg_frag);
    sky_program_ = udit::compile_shaders(svert, sfrag);

    // Prepara los uniforms del skybox

    glUseProgram(sky_program_);
    s_locView_ = glGetUniformLocation(sky_program_, "uView");
    s_locProj_ = glGetUniformLocation(sky_program_, "uProj");
    s_locSkybox_ = glGetUniformLocation(sky_program_, "uSkybox");
    glUniform1i(s_locSkybox_, 0);

    // Prepara los uniforms del terreno

    glUseProgram(program_);
    locModel_ = glGetUniformLocation(program_, "uModel");
    locView_ = glGetUniformLocation(program_, "uView");
    locProj_ = glGetUniformLocation(program_, "uProj");
    t_locDiffuse_ = glGetUniformLocation(program_, "uDiffuse");

    t_locLightDir_ = glGetUniformLocation(program_, "uLightDir");
    t_locLightColor_ = glGetUniformLocation(program_, "uLightColor");
    t_locCameraPos_ = glGetUniformLocation(program_, "uCameraPos");

    glUniform1i(t_locDiffuse_, 0);

    // Prepara los uniforms de las mallas 3D

    glUseProgram(mesh_program_);
    m_locModel_ = glGetUniformLocation(mesh_program_, "uModel");
    m_locView_ = glGetUniformLocation(mesh_program_, "uView");
    m_locProj_ = glGetUniformLocation(mesh_program_, "uProj");
    m_locDiffuse_ = glGetUniformLocation(mesh_program_, "uDiffuse");
    m_locLightDir_ = glGetUniformLocation(mesh_program_, "uLightDir");
    m_locLightColor_ = glGetUniformLocation(mesh_program_, "uLightColor");
    m_locCameraPos_ = glGetUniformLocation(mesh_program_, "uCameraPos");
    glUniform1i(m_locDiffuse_, 0);

    // Prepara los uniforms de los elementos transparentes

    glUseProgram(veg_program_);
    v_locModel_ = glGetUniformLocation(veg_program_, "uModel");
    v_locView_ = glGetUniformLocation(veg_program_, "uView");
    v_locProj_ = glGetUniformLocation(veg_program_, "uProj");
    v_locDiffuse_ = glGetUniformLocation(veg_program_, "uDiffuse");
    glUniform1i(v_locDiffuse_, 0);

    // Prepara los uniforms del postproceso

    glUseProgram(post_program_);
    p_locScene_ = glGetUniformLocation(post_program_, "uScene");
    p_locGamma_ = glGetUniformLocation(post_program_, "uGamma");
    p_locVig_ = glGetUniformLocation(post_program_, "uVignetteStrength");
    glUniform1i(p_locScene_, 0);    
    post_.init(width, height);

}

void Renderer::render(const Scene& scene, float aspect)
{
    
    glm::mat4 view = scene.camera.get_view_matrix();
    glm::mat4 proj = scene.camera.get_proj_matrix(aspect);

    // Renderiza la escena en el FBO

    post_.begin();

    glEnable(GL_DEPTH_TEST);
    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // Renderiza el terreno

    glUseProgram(program_);

    const glm::mat4 terrain_model = scene.terrain.get_uniform_matrix();

    glUniformMatrix4fv(locModel_, 1, GL_FALSE, &terrain_model[0][0]);
    glUniformMatrix4fv(locView_, 1, GL_FALSE, &view[0][0]);
    glUniformMatrix4fv(locProj_, 1, GL_FALSE, &proj[0][0]);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, terrain_tex_);

    // Carga la iluminacion definida por la escena

    glm::vec3 lightDir = glm::normalize(scene.light_dir);
    glm::vec3 lightCol = scene.light_color;
    glm::vec3 camPos = scene.camera.get_world_position();

    glUniform3fv(t_locLightDir_, 1, &lightDir[0]);
    glUniform3fv(t_locLightColor_, 1, &lightCol[0]);
    glUniform3fv(t_locCameraPos_, 1, &camPos[0]);

    scene.terrain.draw();

    // Renderiza las mallas opacas antes de los elementos transparentes

    glUseProgram(mesh_program_);
    glUniformMatrix4fv(m_locView_, 1, GL_FALSE, &view[0][0]);
    glUniformMatrix4fv(m_locProj_, 1, GL_FALSE, &proj[0][0]);
    glUniform3fv(m_locLightDir_, 1, &lightDir[0]);
    glUniform3fv(m_locLightColor_, 1, &lightCol[0]);
    glUniform3fv(m_locCameraPos_, 1, &camPos[0]);

    GLuint bound_mesh_texture = 0;
    for (const Scene::MeshInstance* instance : scene.meshes)
    {
        const auto texture = mesh_textures_.find(instance->texture);
        const GLuint texture_id =
            texture != mesh_textures_.end() ? texture->second : 0;

        if (texture_id != bound_mesh_texture)
        {
            glActiveTexture(GL_TEXTURE0);
            glBindTexture(GL_TEXTURE_2D, texture_id);
            bound_mesh_texture = texture_id;
        }

        const glm::mat4 model = instance->get_uniform_matrix();
        glUniformMatrix4fv(m_locModel_, 1, GL_FALSE, &model[0][0]);
        instance->draw();
    }

    // Renderiza los elementos transparentes de atras hacia delante

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);

    glUseProgram(veg_program_);

    glUniformMatrix4fv(v_locView_, 1, GL_FALSE, &view[0][0]);
    glUniformMatrix4fv(v_locProj_, 1, GL_FALSE, &proj[0][0]);

    transparent_rocks_.assign(
        scene.rocks.begin(),
        scene.rocks.end()
    );

    std::sort(
        transparent_rocks_.begin(),
        transparent_rocks_.end(),
        [&camPos](const Scene::RockInstance* left, const Scene::RockInstance* right)
        {
            const glm::vec3 left_offset = left->get_world_position() - camPos;
            const glm::vec3 right_offset = right->get_world_position() - camPos;
            return glm::dot(left_offset, left_offset) > glm::dot(right_offset, right_offset);
        }
    );

    GLuint bound_texture = 0;
    for (const Scene::RockInstance* instance : transparent_rocks_)
    {
        const auto texture = vegetation_textures_.find(instance->texture);
        const GLuint texture_id =
            texture != vegetation_textures_.end() ? texture->second : 0;

        if (texture_id != bound_texture)
        {
            glActiveTexture(GL_TEXTURE0);
            glBindTexture(GL_TEXTURE_2D, texture_id);
            bound_texture = texture_id;
        }

        const glm::mat4 model = instance->get_uniform_matrix();
        glUniformMatrix4fv(v_locModel_, 1, GL_FALSE, &model[0][0]);
        scene.rock.draw();
    }

    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);

    // Renderiza el skybox al fondo de la escena

    glDepthFunc(GL_LEQUAL);
    glDepthMask(GL_FALSE);

    glUseProgram(sky_program_);
    glUniformMatrix4fv(s_locView_, 1, GL_FALSE, &view[0][0]);
    glUniformMatrix4fv(s_locProj_, 1, GL_FALSE, &proj[0][0]);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_CUBE_MAP, scene.skybox.texture_id());

    scene.skybox.draw();

    glDepthMask(GL_TRUE);
    glDepthFunc(GL_LESS);

    post_.end();

    // Aplica el postproceso sobre la imagen completa

    glDisable(GL_DEPTH_TEST);
    glDisable(GL_BLEND);

    glUseProgram(post_program_);

    glUniform1f(p_locGamma_, 2.2f);
    glUniform1f(p_locVig_, 0.35f);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, post_.color_texture());

    post_.draw();

    glEnable(GL_DEPTH_TEST);
}

bool Renderer::load_from_scene(const Scene& scene)
{
    if (terrain_tex_) glDeleteTextures(1, &terrain_tex_);

    for (const auto& texture : vegetation_textures_)
    {
        if (texture.second) glDeleteTextures(1, &texture.second);
    }
    vegetation_textures_.clear();

    for (const auto& texture : mesh_textures_)
    {
        if (texture.second) glDeleteTextures(1, &texture.second);
    }
    mesh_textures_.clear();
    
    SDL_Log("terrain diffuse path = %s", scene.terrain_diffuse_path.c_str());
    terrain_tex_ = udit::create_texture_2d_rgb(scene.terrain_diffuse_path);
    SDL_Log("terrain_tex_ = %u", terrain_tex_);

    for (const Scene::RockInstance* instance : scene.rocks)
    {
        if (vegetation_textures_.find(instance->texture) == vegetation_textures_.end())
        {
            vegetation_textures_[instance->texture] =
                udit::create_texture_2d_rgba(instance->texture);
        }
    }

    for (const Scene::MeshInstance* instance : scene.meshes)
    {
        if (mesh_textures_.find(instance->texture) == mesh_textures_.end())
        {
            mesh_textures_[instance->texture] =
                udit::create_texture_2d_rgb(instance->texture);
        }
    }

    bool resources_loaded = terrain_tex_ != 0;

    for (const auto& texture : vegetation_textures_)
        resources_loaded = resources_loaded && texture.second != 0;

    for (const auto& texture : mesh_textures_)
        resources_loaded = resources_loaded && texture.second != 0;

    return resources_loaded;
}

void Renderer::resize(int w, int h)
{
    post_.resize(w, h);
}

