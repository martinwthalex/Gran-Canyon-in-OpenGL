#include "Renderer.hpp"
#include "opengl-recipes.hpp"

#include <SDL3/SDL.h>
#include <algorithm>
#include <fstream>
#include <functional>
#include <sstream>

#include <glm.hpp>

namespace
{
    struct Frustum
    {
        glm::vec4 planes[6];

        explicit Frustum(const glm::mat4& view_projection)
        {
            const glm::vec4 row_0(
                view_projection[0][0],
                view_projection[1][0],
                view_projection[2][0],
                view_projection[3][0]
            );
            const glm::vec4 row_1(
                view_projection[0][1],
                view_projection[1][1],
                view_projection[2][1],
                view_projection[3][1]
            );
            const glm::vec4 row_2(
                view_projection[0][2],
                view_projection[1][2],
                view_projection[2][2],
                view_projection[3][2]
            );
            const glm::vec4 row_3(
                view_projection[0][3],
                view_projection[1][3],
                view_projection[2][3],
                view_projection[3][3]
            );

            planes[0] = row_3 + row_0;
            planes[1] = row_3 - row_0;
            planes[2] = row_3 + row_1;
            planes[3] = row_3 - row_1;
            planes[4] = row_3 + row_2;
            planes[5] = row_3 - row_2;

            for (glm::vec4& plane : planes)
            {
                const float normal_length =
                    glm::length(glm::vec3(plane));
                if (normal_length > 0.f)
                    plane /= normal_length;
            }
        }

        bool contains_sphere(
            const glm::vec3& center,
            float radius) const
        {
            for (const glm::vec4& plane : planes)
            {
                const float distance =
                    glm::dot(glm::vec3(plane), center) + plane.w;
                if (distance < -radius)
                    return false;
            }

            return true;
        }
    };

    float get_max_scale(const glm::mat4& matrix)
    {
        return glm::max(
            glm::length(glm::vec3(matrix[0])),
            glm::max(
                glm::length(glm::vec3(matrix[1])),
                glm::length(glm::vec3(matrix[2]))
            )
        );
    }

    bool sphere_is_visible(
        const Frustum& frustum,
        const glm::mat4& model,
        const glm::vec3& local_center,
        float local_radius)
    {
        const glm::vec3 world_center = glm::vec3(
            model * glm::vec4(local_center, 1.f)
        );
        const float world_radius =
            local_radius * get_max_scale(model);
        return frustum.contains_sphere(world_center, world_radius);
    }
}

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
    glFrontFace(GL_CCW);
    glCullFace(GL_BACK);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    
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
    locNormalMatrix_ =
        glGetUniformLocation(program_, "uNormalMatrix");
    locView_ = glGetUniformLocation(program_, "uView");
    locProj_ = glGetUniformLocation(program_, "uProj");
    t_locDiffuse_ = glGetUniformLocation(program_, "uDiffuse");
    t_locAmbient_ = glGetUniformLocation(program_, "uAmbient");
    t_locSpecularStrength_ =
        glGetUniformLocation(program_, "uSpecularStrength");
    t_locShininess_ = glGetUniformLocation(program_, "uShininess");
    t_locFogColor_ = glGetUniformLocation(program_, "uFogColor");
    t_locFogStart_ = glGetUniformLocation(program_, "uFogStart");
    t_locFogEnd_ = glGetUniformLocation(program_, "uFogEnd");
    t_locFogEnabled_ = glGetUniformLocation(program_, "uFogEnabled");

    t_locLightDir_ = glGetUniformLocation(program_, "uLightDir");
    t_locLightColor_ = glGetUniformLocation(program_, "uLightColor");
    t_locCameraPos_ = glGetUniformLocation(program_, "uCameraPos");

    glUniform1i(t_locDiffuse_, 0);

    // Prepara los uniforms de las mallas 3D

    glUseProgram(mesh_program_);
    m_locModel_ = glGetUniformLocation(mesh_program_, "uModel");
    m_locNormalMatrix_ =
        glGetUniformLocation(mesh_program_, "uNormalMatrix");
    m_locView_ = glGetUniformLocation(mesh_program_, "uView");
    m_locProj_ = glGetUniformLocation(mesh_program_, "uProj");
    m_locDiffuse_ = glGetUniformLocation(mesh_program_, "uDiffuse");
    m_locLightDir_ = glGetUniformLocation(mesh_program_, "uLightDir");
    m_locLightColor_ = glGetUniformLocation(mesh_program_, "uLightColor");
    m_locCameraPos_ = glGetUniformLocation(mesh_program_, "uCameraPos");
    m_locAmbient_ = glGetUniformLocation(mesh_program_, "uAmbient");
    m_locSpecularStrength_ =
        glGetUniformLocation(mesh_program_, "uSpecularStrength");
    m_locShininess_ = glGetUniformLocation(mesh_program_, "uShininess");
    m_locFogColor_ = glGetUniformLocation(mesh_program_, "uFogColor");
    m_locFogStart_ = glGetUniformLocation(mesh_program_, "uFogStart");
    m_locFogEnd_ = glGetUniformLocation(mesh_program_, "uFogEnd");
    m_locFogEnabled_ = glGetUniformLocation(mesh_program_, "uFogEnabled");
    glUniform1i(m_locDiffuse_, 0);

    // Prepara los uniforms de los elementos transparentes

    glUseProgram(veg_program_);
    v_locModel_ = glGetUniformLocation(veg_program_, "uModel");
    v_locView_ = glGetUniformLocation(veg_program_, "uView");
    v_locProj_ = glGetUniformLocation(veg_program_, "uProj");
    v_locDiffuse_ = glGetUniformLocation(veg_program_, "uDiffuse");
    v_locCameraPos_ = glGetUniformLocation(veg_program_, "uCameraPos");
    v_locFogColor_ = glGetUniformLocation(veg_program_, "uFogColor");
    v_locFogStart_ = glGetUniformLocation(veg_program_, "uFogStart");
    v_locFogEnd_ = glGetUniformLocation(veg_program_, "uFogEnd");
    v_locFogEnabled_ = glGetUniformLocation(veg_program_, "uFogEnabled");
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
    
    const Camera& camera = scene.camera();
    const Terrain& terrain = scene.terrain();
    const Billboard& rock_billboard = scene.rock_billboard();
    const Skybox& skybox = scene.skybox();
    const Scene::MaterialSettings& terrain_material =
        scene.terrain_material();
    const Scene::MaterialSettings& mesh_material =
        scene.mesh_material();
    const Scene::FogSettings& fog = scene.fog_settings();
    const glm::mat4 view = camera.get_view_matrix();
    const glm::mat4 proj = camera.get_proj_matrix(aspect);
    const Frustum frustum(proj * view);
    const glm::vec3 camera_position = camera.get_world_position();

    visible_meshes_.clear();
    for (const Scene::MeshInstance* instance : scene.meshes())
    {
        if (!instance->resource)
            continue;

        const glm::mat4 model = instance->get_uniform_matrix();
        if (!sphere_is_visible(
            frustum,
            model,
            instance->resource->get_bounds_center(),
            instance->resource->get_bounds_radius()))
        {
            continue;
        }

        const auto texture = mesh_textures_.find(instance->texture);
        visible_meshes_.push_back({
            instance->resource,
            model,
            texture != mesh_textures_.end() ? texture->second : 0
        });
    }

    std::sort(
        visible_meshes_.begin(),
        visible_meshes_.end(),
        [](const MeshDraw& left, const MeshDraw& right)
        {
            if (left.texture != right.texture)
                return left.texture < right.texture;

            return std::less<const Mesh*>()(
                left.resource,
                right.resource
            );
        }
    );

    transparent_rocks_.clear();
    for (const Scene::RockInstance* instance : scene.rocks())
    {
        const glm::mat4 model = instance->get_uniform_matrix();
        if (!sphere_is_visible(
            frustum,
            model,
            glm::vec3(0.f, 0.5f, 0.f),
            0.71f))
        {
            continue;
        }

        const auto texture =
            vegetation_textures_.find(instance->texture);
        const glm::vec3 offset =
            glm::vec3(model[3]) - camera_position;
        transparent_rocks_.push_back({
            model,
            texture != vegetation_textures_.end() ?
                texture->second :
                0,
            glm::dot(offset, offset)
        });
    }

    std::sort(
        transparent_rocks_.begin(),
        transparent_rocks_.end(),
        [](const TransparentDraw& left, const TransparentDraw& right)
        {
            return left.distance_squared > right.distance_squared;
        }
    );

    // Renderiza la escena en el FBO

    post_.begin();

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
    glActiveTexture(GL_TEXTURE0);

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    GLuint bound_texture_2d = 0;
    const auto bind_texture_2d = [&bound_texture_2d](GLuint texture)
    {
        if (bound_texture_2d == texture)
            return;

        glBindTexture(GL_TEXTURE_2D, texture);
        bound_texture_2d = texture;
    };

    // Sube la niebla de escena al shader activo

    const auto upload_fog = [&fog](
        GLint color_location,
        GLint start_location,
        GLint end_location,
        GLint enabled_location)
    {
        glUniform3fv(color_location, 1, &fog.color[0]);
        glUniform1f(start_location, fog.start);
        glUniform1f(end_location, fog.end);
        glUniform1i(enabled_location, fog.enabled ? 1 : 0);
    };

    // Renderiza el terreno

    glUseProgram(program_);

    const glm::mat4 terrain_model = terrain.get_uniform_matrix();
    const glm::mat3 terrain_normal_matrix =
        glm::transpose(glm::inverse(glm::mat3(terrain_model)));

    glUniformMatrix4fv(locModel_, 1, GL_FALSE, &terrain_model[0][0]);
    glUniformMatrix3fv(
        locNormalMatrix_,
        1,
        GL_FALSE,
        &terrain_normal_matrix[0][0]
    );
    glUniformMatrix4fv(locView_, 1, GL_FALSE, &view[0][0]);
    glUniformMatrix4fv(locProj_, 1, GL_FALSE, &proj[0][0]);

    bind_texture_2d(terrain_tex_);

    // Carga la iluminacion definida por la escena

    const glm::vec3 lightDir = glm::normalize(scene.light_direction());
    const glm::vec3 lightCol = scene.light_color_value();

    glUniform3fv(t_locLightDir_, 1, &lightDir[0]);
    glUniform3fv(t_locLightColor_, 1, &lightCol[0]);
    glUniform3fv(t_locCameraPos_, 1, &camera_position[0]);
    glUniform1f(t_locAmbient_, terrain_material.ambient);
    glUniform1f(
        t_locSpecularStrength_,
        terrain_material.specular_strength
    );
    glUniform1f(t_locShininess_, terrain_material.shininess);
    upload_fog(
        t_locFogColor_,
        t_locFogStart_,
        t_locFogEnd_,
        t_locFogEnabled_
    );

    terrain.draw();

    // Renderiza las mallas opacas antes de los elementos transparentes

    glUseProgram(mesh_program_);
    glUniformMatrix4fv(m_locView_, 1, GL_FALSE, &view[0][0]);
    glUniformMatrix4fv(m_locProj_, 1, GL_FALSE, &proj[0][0]);
    glUniform3fv(m_locLightDir_, 1, &lightDir[0]);
    glUniform3fv(m_locLightColor_, 1, &lightCol[0]);
    glUniform3fv(m_locCameraPos_, 1, &camera_position[0]);
    glUniform1f(m_locAmbient_, mesh_material.ambient);
    glUniform1f(
        m_locSpecularStrength_,
        mesh_material.specular_strength
    );
    glUniform1f(m_locShininess_, mesh_material.shininess);
    upload_fog(
        m_locFogColor_,
        m_locFogStart_,
        m_locFogEnd_,
        m_locFogEnabled_
    );

    const Mesh* bound_mesh = nullptr;
    for (const MeshDraw& draw : visible_meshes_)
    {
        bind_texture_2d(draw.texture);

        if (draw.resource != bound_mesh)
        {
            draw.resource->bind();
            bound_mesh = draw.resource;
        }

        glUniformMatrix4fv(
            m_locModel_,
            1,
            GL_FALSE,
            &draw.model[0][0]
        );
        const glm::mat3 normal_matrix =
            glm::transpose(glm::inverse(glm::mat3(draw.model)));
        glUniformMatrix3fv(
            m_locNormalMatrix_,
            1,
            GL_FALSE,
            &normal_matrix[0][0]
        );
        draw.resource->draw_bound();
    }
    glBindVertexArray(0);

    // Renderiza los elementos transparentes de atras hacia delante

    glDisable(GL_CULL_FACE);
    glEnable(GL_BLEND);
    glDepthMask(GL_FALSE);

    glUseProgram(veg_program_);

    glUniformMatrix4fv(v_locView_, 1, GL_FALSE, &view[0][0]);
    glUniformMatrix4fv(v_locProj_, 1, GL_FALSE, &proj[0][0]);
    glUniform3fv(v_locCameraPos_, 1, &camera_position[0]);
    upload_fog(
        v_locFogColor_,
        v_locFogStart_,
        v_locFogEnd_,
        v_locFogEnabled_
    );

    if (!transparent_rocks_.empty())
        rock_billboard.bind();

    for (const TransparentDraw& draw : transparent_rocks_)
    {
        bind_texture_2d(draw.texture);

        glUniformMatrix4fv(
            v_locModel_,
            1,
            GL_FALSE,
            &draw.model[0][0]
        );
        rock_billboard.draw_bound();
    }
    glBindVertexArray(0);

    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);

    // Renderiza el skybox al fondo de la escena

    glDepthFunc(GL_LEQUAL);
    glDepthMask(GL_FALSE);

    glUseProgram(sky_program_);
    glUniformMatrix4fv(s_locView_, 1, GL_FALSE, &view[0][0]);
    glUniformMatrix4fv(s_locProj_, 1, GL_FALSE, &proj[0][0]);

    glBindTexture(GL_TEXTURE_CUBE_MAP, skybox.texture_id());

    skybox.draw();

    glDepthMask(GL_TRUE);
    glDepthFunc(GL_LESS);

    post_.end();

    // Aplica el postproceso sobre la imagen completa

    glDisable(GL_DEPTH_TEST);
    glDisable(GL_BLEND);

    glUseProgram(post_program_);

    glUniform1f(p_locGamma_, 2.2f);
    glUniform1f(p_locVig_, 0.35f);

    bind_texture_2d(post_.color_texture());

    post_.draw();

    glEnable(GL_DEPTH_TEST);
}

bool Renderer::load_from_scene(const Scene& scene)
{
    const Scene::TerrainSettings& terrain_settings =
        scene.terrain_settings();
    visible_meshes_.reserve(scene.meshes().size());
    transparent_rocks_.reserve(scene.rocks().size());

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
    
    SDL_Log("terrain diffuse path = %s", terrain_settings.diffuse_path.c_str());
    terrain_tex_ = udit::create_texture_2d_rgb(terrain_settings.diffuse_path);
    SDL_Log("terrain_tex_ = %u", terrain_tex_);

    for (const Scene::RockInstance* instance : scene.rocks())
    {
        if (vegetation_textures_.find(instance->texture) == vegetation_textures_.end())
        {
            vegetation_textures_[instance->texture] =
                udit::create_texture_2d_rgba(instance->texture);
        }
    }

    for (const Scene::MeshInstance* instance : scene.meshes())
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

