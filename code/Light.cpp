/**
 * @file Light.cpp
 * @brief Implementa la luz direccional animada
 */
#include "Light.hpp"

#include <gtc/matrix_transform.hpp>

void Light::set(const glm::vec3& direction, const glm::vec3& color)
{
    direction_ = direction;
    color_ = color;

    const float light_length = glm::length(direction_);
    if (light_length > 0.f)
        base_direction_ = direction_ / light_length;
}

void Light::update(float dt)
{
    time_ += dt;

    glm::mat4 rotation_matrix(1.f);
    rotation_matrix =
        glm::rotate(rotation_matrix, time_ * speed_, axis_);

    const glm::vec3 rotated_direction =
        glm::vec3(rotation_matrix * glm::vec4(base_direction_, 0.f));
    direction_ = glm::normalize(rotated_direction);

    const float height = glm::clamp(-direction_.y, 0.f, 1.f);
    const glm::vec3 warm_color(1.f, 0.55f, 0.25f);
    const glm::vec3 white_color(1.f);
    const glm::vec3 sun_color = glm::mix(warm_color, white_color, height);
    const float intensity = 0.15f + 0.85f * height;
    color_ = sun_color * intensity;
}

const glm::vec3& Light::direction() const
{
    return direction_;
}

const glm::vec3& Light::color() const
{
    return color_;
}
