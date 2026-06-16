/**
 * @file Camera.cpp
 * @brief Implementa el movimiento y las matrices de camara
 */
#include "Camera.hpp"

#include <algorithm>
#include <cmath>
#include <gtc/matrix_inverse.hpp>
#include <gtc/matrix_transform.hpp>

Camera::Camera()
{
    position = glm::vec3(0.f, 40.f, 80.f);
    set_yaw(-90.f);
    set_pitch(-30.f);
}

glm::vec3 Camera::get_forward() const
{
    const float yaw = glm::radians(get_yaw());
    const float pitch = glm::radians(get_pitch());

    glm::vec3 forward;
    forward.x = std::cos(yaw) * std::cos(pitch);
    forward.y = std::sin(pitch);
    forward.z = std::sin(yaw) * std::cos(pitch);
    return glm::normalize(forward);
}

glm::mat4 Camera::get_view_matrix() const
{
    return glm::inverse(get_uniform_matrix());
}

glm::mat4 Camera::get_proj_matrix(float aspect) const
{
    return glm::perspective(glm::radians(fov), aspect, 0.1f, 500.f);
}

float Camera::get_yaw() const
{
    return -rotation.y - 90.f;
}

float Camera::get_pitch() const
{
    return rotation.x;
}

void Camera::set_yaw(float yaw)
{
    rotation.y = -yaw - 90.f;
}

void Camera::set_pitch(float pitch)
{
    rotation.x = glm::clamp(pitch, -89.f, 89.f);
}

void Camera::process_keyboard(bool w, bool a, bool s, bool d, bool up, bool down, float dt)
{
    const glm::vec3 forward = get_forward();
    const glm::vec3 right = glm::normalize(glm::cross(forward, glm::vec3(0.f, 1.f, 0.f)));
    const float velocity = move_speed * dt;

    if (w) position += forward * velocity;
    if (s) position -= forward * velocity;
    if (d) position += right * velocity;
    if (a) position -= right * velocity;
    if (up) position.y += velocity;
    if (down) position.y -= velocity;
}

void Camera::process_mouse(float dx, float dy)
{
    set_yaw(get_yaw() + dx * mouse_sens);
    set_pitch(get_pitch() - dy * mouse_sens);
}
