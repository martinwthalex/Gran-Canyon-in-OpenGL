#include "Camera.hpp"
#include <gtc/matrix_transform.hpp>
#include <algorithm>
#include <cmath>

static glm::vec3 forward_from_yaw_pitch(float yaw_deg, float pitch_deg)
{
    const float yaw = glm::radians(yaw_deg);
    const float pitch = glm::radians(pitch_deg);

    glm::vec3 f;
    f.x = std::cos(yaw) * std::cos(pitch);
    f.y = std::sin(pitch);
    f.z = std::sin(yaw) * std::cos(pitch);
    return glm::normalize(f);
}

glm::mat4 Camera::get_view_matrix() const
{
    glm::vec3 f = forward_from_yaw_pitch(yaw, pitch);
    return glm::lookAt(position, position + f, glm::vec3(0.f, 1.f, 0.f));
}

glm::mat4 Camera::get_proj_matrix(float aspect) const
{
    return glm::perspective(glm::radians(fov), aspect, 0.1f, 500.f);
}

void Camera::process_keyboard(bool w, bool a, bool s, bool d, bool up, bool down, float dt)
{
    glm::vec3 f = forward_from_yaw_pitch(yaw, pitch);
    glm::vec3 right = glm::normalize(glm::cross(f, glm::vec3(0.f, 1.f, 0.f)));

    float v = move_speed * dt;

    if (w) position += f * v;
    if (s) position -= f * v;
    if (d) position += right * v;
    if (a) position -= right * v;

    if (up)   position.y += v;
    if (down) position.y -= v;
}

void Camera::process_mouse(float dx, float dy)
{
    yaw += dx * mouse_sens;
    pitch -= dy * mouse_sens;

    pitch = glm::clamp(pitch, -89.f, 89.f);
}
