#include "Renderer.hpp"
#include "opengl-recipes.hpp"

#include <SDL3/SDL.h>
#include <fstream>
#include <sstream>

#include <glm.hpp>
#include <gtc/matrix_transform.hpp>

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

void Renderer::init()
{
    glEnable(GL_TEXTURE_CUBE_MAP_SEAMLESS);
    
    const std::string vert = read_text_file("shaders/terrain.vert");
    const std::string frag = read_text_file("shaders/terrain.frag");

    const std::string veg_vert = read_text_file("shaders/vegetation.vert");
    const std::string veg_frag = read_text_file("shaders/vegetation.frag");

    const std::string svert = read_text_file("shaders/skybox.vert");
    const std::string sfrag = read_text_file("shaders/skybox.frag");

    // POST shaders
    const std::string pvert = read_text_file("shaders/post.vert");
    const std::string pfrag = read_text_file("shaders/post.frag");
    post_program_ = udit::compile_shaders(pvert, pfrag);
    
    program_ = udit::compile_shaders(vert, frag);
    veg_program_ = udit::compile_shaders(veg_vert, veg_frag);
    sky_program_ = udit::compile_shaders(svert, sfrag);

    // Skybox
    glUseProgram(sky_program_);
    s_locView_ = glGetUniformLocation(sky_program_, "uView");
    s_locProj_ = glGetUniformLocation(sky_program_, "uProj");
    s_locSkybox_ = glGetUniformLocation(sky_program_, "uSkybox");
    glUniform1i(s_locSkybox_, 0);

    // terreno

    glUseProgram(program_);
    locModel_ = glGetUniformLocation(program_, "uModel");
    locView_ = glGetUniformLocation(program_, "uView");
    locProj_ = glGetUniformLocation(program_, "uProj");
    t_locDiffuse_ = glGetUniformLocation(program_, "uDiffuse");

    t_locLightDir_ = glGetUniformLocation(program_, "uLightDir");
    t_locLightColor_ = glGetUniformLocation(program_, "uLightColor");
    t_locCameraPos_ = glGetUniformLocation(program_, "uCameraPos");

    glUniform1i(t_locDiffuse_, 0);

    // ROCAS (vegetacion)

    glUseProgram(veg_program_);
    v_locModel_ = glGetUniformLocation(veg_program_, "uModel");
    v_locView_ = glGetUniformLocation(veg_program_, "uView");
    v_locProj_ = glGetUniformLocation(veg_program_, "uProj");
    v_locDiffuse_ = glGetUniformLocation(veg_program_, "uDiffuse");
    glUniform1i(v_locDiffuse_, 0);

    // Postprocesado

    glUseProgram(post_program_);
    p_locScene_ = glGetUniformLocation(post_program_, "uScene");
    p_locGamma_ = glGetUniformLocation(post_program_, "uGamma");
    p_locVig_ = glGetUniformLocation(post_program_, "uVignetteStrength");
    glUniform1i(p_locScene_, 0);    
    post_.init(1600, 800); // mismas dimensiones de cuando inicializamos la ventana

}

void Renderer::render(const Scene& scene, float aspect)
{
    
    glm::mat4 view = scene.camera.get_view_matrix();
    glm::mat4 proj = scene.camera.get_proj_matrix(aspect);

    // Escena en FBO

    post_.begin();

    glEnable(GL_DEPTH_TEST);
    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // Se renderiza el TERRENO

    glUseProgram(program_);

    glm::mat4 terrain_model(1.f);

    glUniformMatrix4fv(locModel_, 1, GL_FALSE, &terrain_model[0][0]);
    glUniformMatrix4fv(locView_, 1, GL_FALSE, &view[0][0]);
    glUniformMatrix4fv(locProj_, 1, GL_FALSE, &proj[0][0]);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, terrain_tex_);

    // Se carga la LUZ desde SCENE

    glm::vec3 lightDir = glm::normalize(scene.light_dir);
    glm::vec3 lightCol = scene.light_color;
    glm::vec3 camPos = scene.camera.position; // o getter

    glUniform3fv(t_locLightDir_, 1, &lightDir[0]);
    glUniform3fv(t_locLightColor_, 1, &lightCol[0]);
    glUniform3fv(t_locCameraPos_, 1, &camPos[0]);

    scene.terrain.draw();

    // Se renderizan las ROCAS

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);

    glUseProgram(veg_program_);

    glUniformMatrix4fv(v_locView_, 1, GL_FALSE, &view[0][0]);
    glUniformMatrix4fv(v_locProj_, 1, GL_FALSE, &proj[0][0]);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, veg_tex_);

    for (const auto& inst : scene.rocks)// los trees son rocks
    {
        
        glm::mat4 m(1.f);
        m = glm::translate(m, inst.pos);
        m = glm::scale(m, glm::vec3(inst.scale));

        glUniformMatrix4fv(v_locModel_, 1, GL_FALSE, &m[0][0]);
        scene.rock.draw();

    }

    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);

    // Se renderiza el SKYBOX

    glDepthFunc(GL_LEQUAL);
    glDepthMask(GL_FALSE);

    glUseProgram(sky_program_);
    glUniformMatrix4fv(s_locView_, 1, GL_FALSE, &view[0][0]);
    glUniformMatrix4fv(s_locProj_, 1, GL_FALSE, &proj[0][0]);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_CUBE_MAP, scene.skybox.texture_id());

    scene.skybox.draw(sky_program_);

    glDepthMask(GL_TRUE);
    glDepthFunc(GL_LESS);

    post_.end();

    // Pass 2 - post pantalla

    glDisable(GL_DEPTH_TEST);
    glDisable(GL_BLEND);

    glUseProgram(post_program_);

    glUniform1f(p_locGamma_, 2.2f);
    glUniform1f(p_locVig_, 0.35f);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, post_.color_texture());

    post_.draw(post_program_);

    glEnable(GL_DEPTH_TEST);
}

void Renderer::load_from_scene(Scene& scene) {
    
    SDL_Log("terrain diffuse path = %s", scene.terrain_diffuse_path.c_str());
    terrain_tex_ = udit::create_texture_2d_rgb(scene.terrain_diffuse_path);
    SDL_Log("terrain_tex_ = %u", terrain_tex_);

    if (!scene.rocks.empty())
        veg_tex_ = udit::create_texture_2d_rgba(scene.rocks[0].texture);

}

void Renderer::resize(int w, int h) {
    post_.resize(w, h);
}

