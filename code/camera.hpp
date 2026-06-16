/**
 * @file Camera.hpp
 * @brief Declara la camara navegable de la escena
 */
#pragma once

#include "Node.hpp"

/**
 * @brief Camara libre basada en posicion, yaw y pitch
 */
class Camera : public Node
{
public:
    Camera();

    float fov = 60.f;
    float move_speed = 10.f;
    float mouse_sens = 0.12f;

    /**
     * @brief Calcula la matriz de vista desde la transformacion global
     */
    glm::mat4 get_view_matrix() const;

    /**
     * @brief Calcula la matriz de proyeccion en perspectiva
     */
    glm::mat4 get_proj_matrix(float aspect) const;

    float get_yaw() const;
    float get_pitch() const;
    void set_yaw(float yaw);
    void set_pitch(float pitch);

    /**
     * @brief Procesa el desplazamiento de teclado de la camara
     */
    void process_keyboard(bool w, bool a, bool s, bool d, bool up, bool down, float dt);

    /**
     * @brief Procesa la rotacion de raton de la camara
     */
    void process_mouse(float dx, float dy);

private:
    glm::vec3 get_forward() const;
};
