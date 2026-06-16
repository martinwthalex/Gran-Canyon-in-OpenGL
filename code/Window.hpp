/**
 * @file Window.hpp
 * @brief Declara la ventana SDL con contexto OpenGL
 */
#pragma once

#include <SDL3/SDL.h>
#include <string>

namespace udit
{
    
    /**
     * @brief Gestiona la ventana nativa y el contexto OpenGL asociado
     */
    class Window
    {
    public:

        /**
         * @brief Parametros usados para crear el contexto OpenGL
         */
        struct OpenGL_Context_Settings
        {
            unsigned version_major       = 3;
            unsigned version_minor       = 3;
            bool     core_profile        = true;
            unsigned depth_buffer_size   = 24;
            unsigned stencil_buffer_size = 0;
            bool     enable_vsync        = true;
        };

    private:

        SDL_Window* window_handle = nullptr;
        SDL_GLContext opengl_context = nullptr;

    public:

        /**
         * @brief Crea una ventana con titulo std::string
         */
        Window
        (
            const std::string & title,
            unsigned width, 
            unsigned height, 
            const OpenGL_Context_Settings & context_details
        )
        :
            Window(title.c_str (), width, height, context_details)
        {
        }

        /**
         * @brief Crea una ventana y su contexto OpenGL
         */
        Window
        (
            const char * title, 
            unsigned width, 
            unsigned height, 
            const OpenGL_Context_Settings & context_details
        );

       /**
        * @brief Libera el contexto OpenGL y cierra SDL video
        */
       ~Window();

    public:

        Window(const Window & ) = delete;

        Window & operator = (const Window & ) = delete;
        
        Window(Window&&) = delete;
        Window& operator=(Window&&) = delete;

    public:

        /**
         * @brief Intercambia los buffers de la ventana
         */
        void swap_buffers ();

        /**
         * @brief Devuelve el manejador nativo de SDL
         */
        SDL_Window* get_native_handle() const { return window_handle; }
    };

}
