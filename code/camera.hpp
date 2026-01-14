#pragma once
#include <glm.hpp>

class Camera
{
public:
    glm::vec3 position{ 0.f, 40.f, 80.f };  // vector posicion de la camara

    float yaw = -90.f;                      // camara mirando hacia -Z
    float pitch = -30.f;

    float fov = 60.f;

    float move_speed = 10.f;                // medida en unidades por segundo
    float mouse_sens = 0.12f;               //   medida en grados por pixel

public:
    
    // Obtiene las matrices
    
    glm::mat4 get_view_matrix() const;
    glm::mat4 get_proj_matrix(float aspect) const;

    // Procesan los eventos de teclado y raton

    void process_keyboard(bool w, bool a, bool s, bool d, bool up, bool down, float dt);
    void process_mouse(float dx, float dy);
};
