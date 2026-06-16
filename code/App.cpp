/**
 * @file App.cpp
 * @brief Implementa el ciclo principal de la aplicacion
 */
#include "App.hpp"
#include <glad/gl.h>
#include "SceneLoader.hpp"
#include <stdexcept>

App::App(udit::Window& window)
    : window_(window)
{
    
    // Viewport inicial + aspect

    int w = 0, h = 0;
    SDL_GetWindowSizeInPixels(window_.get_native_handle(), &w, &h);
    glViewport(0, 0, w, h);
    aspect_ = (h != 0) ? float(w) / float(h) : aspect_;

    glEnable(GL_DEPTH_TEST);
    glClearColor(0.05f, 0.05f, 0.08f, 1.f);

    // Activa el movimiento relativo del raton

    SDL_SetWindowRelativeMouseMode(window_.get_native_handle(), true);

    // Carga la escena desde archivo .scene

    if (!udit::load_scene_from_file(scene_, "assets/scenes/landscape.scene"))
    {
        throw std::runtime_error("Could not load scene file");
    }
    if (!scene_.build_from_loaded_data())
        throw std::runtime_error("Could not build scene resources");

    // Inicializa renderer (compila shaders, etc.)

    renderer_.init(w, h);

    // Carga las texturas definidas por la escena

    if (!renderer_.load_from_scene(scene_))
        throw std::runtime_error("Could not load scene textures");

    // Init timing

    last_counter_ = SDL_GetPerformanceCounter();
    freq_ = (double)SDL_GetPerformanceFrequency();
}

void App::run()
{

    while (!exit_)
    {
        Uint64 now = SDL_GetPerformanceCounter();
        float dt = float((now - last_counter_) / freq_);
        last_counter_ = now;

        SDL_Event e;
        while (SDL_PollEvent(&e))
            handle_event(e);

        update(dt);
        render();

        window_.swap_buffers();
    }
}

void App::handle_event(const SDL_Event& e)
{
    if (e.type == SDL_EVENT_QUIT)
        exit_ = true;

    if (e.type == SDL_EVENT_KEY_DOWN && e.key.key == SDLK_ESCAPE)
        exit_ = true;

    if (e.type == SDL_EVENT_MOUSE_MOTION)
        scene_.camera().process_mouse((float)e.motion.xrel, (float)e.motion.yrel);

    if (
        e.type == SDL_EVENT_WINDOW_RESIZED ||
        e.type == SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED)
    {
        int w = 0, h = 0;
        SDL_GetWindowSizeInPixels(window_.get_native_handle(), &w, &h);
        if (w <= 0 || h <= 0)
            return;

        glViewport(0, 0, w, h);
        renderer_.resize(w, h);
        if (h != 0) aspect_ = float(w) / float(h);
    }
}

void App::update(float dt)
{
    // Eventos de teclado

    const bool* keys = SDL_GetKeyboardState(nullptr);

    scene_.camera().process_keyboard(
        keys[SDL_SCANCODE_W],
        keys[SDL_SCANCODE_A],
        keys[SDL_SCANCODE_S],
        keys[SDL_SCANCODE_D],
        keys[SDL_SCANCODE_SPACE],
        keys[SDL_SCANCODE_LCTRL],
        dt
    );

    scene_.update(dt);
}

void App::render()
{
    renderer_.render(scene_, aspect_);
}
