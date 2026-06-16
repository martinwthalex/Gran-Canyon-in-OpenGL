/**
 * @file App.hpp
 * @brief Declara la aplicacion principal
 */
#pragma once
#include <SDL3/SDL.h>
#include "Window.hpp"
#include "Scene.hpp"
#include "Renderer.hpp"

/**
 * @brief Coordina ventana, escena, entrada de usuario y renderer
 */
class App
{
public:
    /**
     * @brief Inicializa la aplicacion y carga la escena principal
     */
    explicit App(udit::Window& window);

    /**
     * @brief Ejecuta el bucle principal hasta que se solicita la salida
     */
    void run();

private:
    /**
     * @brief Procesa eventos de SDL
     */
    void handle_event(const SDL_Event& e);

    /**
     * @brief Actualiza camara y escena usando el tiempo transcurrido
     */
    void update(float dt);

    /**
     * @brief Renderiza el frame actual
     */
    void render();

private:
    udit::Window& window_;
    Scene         scene_;
    Renderer      renderer_;

    bool  exit_ = false;
    float aspect_ = 16.f / 9.f;

    Uint64 last_counter_ = 0;
    double freq_ = 0.0;// frequencia para la camara
};
