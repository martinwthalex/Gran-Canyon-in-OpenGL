#pragma once

#include "Node.hpp"

class Camera : public Node
{
public:
    Camera();

    float fov = 60.f;
    float move_speed = 10.f;
    float mouse_sens = 0.12f;

    glm::mat4 get_view_matrix() const;
    glm::mat4 get_proj_matrix(float aspect) const;

    float get_yaw() const;
    float get_pitch() const;
    void set_yaw(float yaw);
    void set_pitch(float pitch);

    // Procesa el movimiento de la camara con teclado y raton

    void process_keyboard(bool w, bool a, bool s, bool d, bool up, bool down, float dt);
    void process_mouse(float dx, float dy);

private:
    glm::vec3 get_forward() const;
};
