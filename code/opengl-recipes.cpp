/**
 * @file opengl-recipes.cpp
 * @brief Implementa utilidades de compilacion de shaders
 */
#include "opengl-recipes.hpp"

#include <SDL3/SDL.h>
#include <stdexcept>

using namespace std;

namespace udit
{
    GLuint compile_shaders(
        const string& vertex_shader_code,
        const string& fragment_shader_code)
    {
        GLint succeeded = GL_FALSE;
        GLuint vertex_shader_id = glCreateShader(GL_VERTEX_SHADER);
        GLuint fragment_shader_id = glCreateShader(GL_FRAGMENT_SHADER);
        GLuint program_id = 0;

        const char* vertex_shaders_code[] = {
            vertex_shader_code.c_str()
        };
        const char* fragment_shaders_code[] = {
            fragment_shader_code.c_str()
        };
        const GLint vertex_shaders_size[] = {
            GLint(vertex_shader_code.size())
        };
        const GLint fragment_shaders_size[] = {
            GLint(fragment_shader_code.size())
        };

        glShaderSource(
            vertex_shader_id,
            1,
            vertex_shaders_code,
            vertex_shaders_size
        );
        glShaderSource(
            fragment_shader_id,
            1,
            fragment_shaders_code,
            fragment_shaders_size
        );

        try
        {
            // Compila y comprueba los shaders

            glCompileShader(vertex_shader_id);
            glCompileShader(fragment_shader_id);

            glGetShaderiv(
                vertex_shader_id,
                GL_COMPILE_STATUS,
                &succeeded
            );
            if (!succeeded)
                show_compilation_error(vertex_shader_id);

            glGetShaderiv(
                fragment_shader_id,
                GL_COMPILE_STATUS,
                &succeeded
            );
            if (!succeeded)
                show_compilation_error(fragment_shader_id);

            // Enlaza ambos shaders en el programa final

            program_id = glCreateProgram();
            glAttachShader(program_id, vertex_shader_id);
            glAttachShader(program_id, fragment_shader_id);
            glLinkProgram(program_id);

            glGetProgramiv(program_id, GL_LINK_STATUS, &succeeded);
            if (!succeeded)
                show_linkage_error(program_id);
        }
        catch (...)
        {
            if (program_id)
                glDeleteProgram(program_id);

            glDeleteShader(vertex_shader_id);
            glDeleteShader(fragment_shader_id);
            throw;
        }

        glDeleteShader(vertex_shader_id);
        glDeleteShader(fragment_shader_id);
        return program_id;
    }

    void show_compilation_error(GLuint shader_id)
    {
        static const char* message = "Error compiling a shader";

        string info_log;
        GLint info_log_length = 0;
        glGetShaderiv(shader_id, GL_INFO_LOG_LENGTH, &info_log_length);
        info_log.resize(size_t(info_log_length));

        if (info_log_length > 0)
        {
            glGetShaderInfoLog(
                shader_id,
                info_log_length,
                nullptr,
                &info_log[0]
            );
        }

        SDL_ShowSimpleMessageBox(
            SDL_MESSAGEBOX_ERROR,
            message,
            info_log.c_str(),
            nullptr
        );
        throw runtime_error(string(message) + ": " + info_log);
    }

    void show_linkage_error(GLuint program_id)
    {
        static const char* message = "Error linking the shaders";

        string info_log;
        GLint info_log_length = 0;
        glGetProgramiv(program_id, GL_INFO_LOG_LENGTH, &info_log_length);
        info_log.resize(size_t(info_log_length));

        if (info_log_length > 0)
        {
            glGetProgramInfoLog(
                program_id,
                info_log_length,
                nullptr,
                &info_log[0]
            );
        }

        SDL_ShowSimpleMessageBox(
            SDL_MESSAGEBOX_ERROR,
            message,
            info_log.c_str(),
            nullptr
        );
        throw runtime_error(string(message) + ": " + info_log);
    }
}
