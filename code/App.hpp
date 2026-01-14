#pragma once
#include <SDL3/SDL.h>
#include "Window.hpp"
#include "Scene.hpp"
#include "Renderer.hpp"

class App
{
public:
    
    // constructor de la clase App que inicializa y carga la escena

    explicit App(udit::Window& window);

    // funcion que contiene el bucle principal
    
    void run();

private:
    
    // gestiona los eventos del usuario

    void handle_event(const SDL_Event& e);

    // gestiona los eventos de teclado para la camara
    
    void update(float dt);
    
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
