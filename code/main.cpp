/**
 * @file main.cpp
 * @brief Punto de entrada de la aplicacion
 */
#include "Window.hpp"
#include "App.hpp"
#include <cstdlib>
#include <exception>
#include <iostream>

int main(int, char* [])
{
    try
    {
        udit::Window::OpenGL_Context_Settings gls;
        gls.version_major = 3;
        gls.version_minor = 3;
        gls.core_profile = true;
        gls.depth_buffer_size = 24;
        gls.enable_vsync = true;

        udit::Window window("MyLandscape", 1600, 800, gls);

        App app(window);
        app.run();
        return EXIT_SUCCESS;
    }
    catch (const std::exception& error)
    {
        std::cerr << "Application error: " << error.what() << '\n';
        return EXIT_FAILURE;
    }
}
