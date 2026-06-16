/**
 * @file Window.cpp
 * @brief Implementa la gestion de ventana y contexto OpenGL
 */
#include <glad/gl.h>
#include <SDL3/SDL_opengl.h>
#include "Window.hpp"
#include <stdexcept>

namespace udit
{
 
    Window::Window
    (
        const char * title,
        unsigned width, 
        unsigned height, 
        const OpenGL_Context_Settings & context_details
    )
    {
        // Se inicializa SDL

        if (not SDL_InitSubSystem (SDL_INIT_VIDEO))
        {
            throw std::runtime_error(SDL_GetError());
        }

        // Se preconfigura el contexto de OpenGL:

        SDL_GL_SetAttribute (SDL_GL_CONTEXT_MAJOR_VERSION, context_details.version_major);
        SDL_GL_SetAttribute (SDL_GL_CONTEXT_MINOR_VERSION, context_details.version_minor);
        SDL_GL_SetAttribute (SDL_GL_CONTEXT_PROFILE_MASK,  context_details.core_profile ? SDL_GL_CONTEXT_PROFILE_CORE : SDL_GL_CONTEXT_PROFILE_COMPATIBILITY);
        SDL_GL_SetAttribute (SDL_GL_DOUBLEBUFFER,          1);
        SDL_GL_SetAttribute (SDL_GL_ACCELERATED_VISUAL,    1);

        if (context_details.depth_buffer_size  ) SDL_GL_SetAttribute (SDL_GL_DEPTH_SIZE,     context_details.depth_buffer_size);
        if (context_details.stencil_buffer_size) SDL_GL_SetAttribute (SDL_GL_STENCIL_SIZE, context_details.stencil_buffer_size);

        // Se crea la ventana activando el soporte para OpenGL:

        window_handle = SDL_CreateWindow
        (
            title,
            int(width ),
            int(height),
            SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE
        );

        if (!window_handle)
        {
            const std::string error = SDL_GetError();
            SDL_QuitSubSystem(SDL_INIT_VIDEO);
            throw std::runtime_error(error);
        }

        // Se crea un contexto de OpenGL asociado a la ventana:

        opengl_context = SDL_GL_CreateContext (window_handle);

        if (!opengl_context)
        {
            const std::string error = SDL_GetError();
            SDL_DestroyWindow(window_handle);
            window_handle = nullptr;
            SDL_QuitSubSystem(SDL_INIT_VIDEO);
            throw std::runtime_error(error);
        }

        // Una vez se ha creado el contexto de OpenGL ya se puede inicializar GLAD:

        const int glad_is_initialized = gladLoaderLoadGL();
        if (!glad_is_initialized)
        {
            SDL_GL_DestroyContext(opengl_context);
            SDL_DestroyWindow(window_handle);
            opengl_context = nullptr;
            window_handle = nullptr;
            SDL_QuitSubSystem(SDL_INIT_VIDEO);
            throw std::runtime_error("Could not initialize GLAD");
        }

        // Se activa la sincronizacion con el refresco vertical del display

        if (!SDL_GL_SetSwapInterval(context_details.enable_vsync ? 1 : 0))
            SDL_Log("Could not configure vertical sync: %s", SDL_GetError());
    }

    Window::~Window()
    {
        gladLoaderUnloadGL ();

        if (opengl_context)
        {
            SDL_GL_DestroyContext (opengl_context);
        }

        if (window_handle)
        {
            SDL_DestroyWindow (window_handle);
        }

        SDL_QuitSubSystem (SDL_INIT_VIDEO);
    }

    void Window::swap_buffers ()
    {
        SDL_GL_SwapWindow (window_handle);
    }

}
