/**
 * @file Light.hpp
 * @brief Declara la luz direccional animada de la escena
 */
#pragma once

#include <glm.hpp>

/**
 * @brief Representa una luz direccional con animacion solar simple
 *
 * La clase conserva la direccion base y recalcula direccion, color e intensidad
 * durante la actualizacion de la escena.
 */
class Light
{
public:
    /**
     * @brief Configura la direccion y el color inicial de la luz
     */
    void set(const glm::vec3& direction, const glm::vec3& color);

    /**
     * @brief Actualiza la animacion de la luz en funcion del tiempo
     */
    void update(float dt);

    /**
     * @brief Devuelve la direccion actual de la luz
     */
    const glm::vec3& direction() const;

    /**
     * @brief Devuelve el color actual de la luz
     */
    const glm::vec3& color() const;

private:
    float time_ = 0.f;
    float speed_ = 0.5f;
    glm::vec3 axis_ = glm::vec3(0.f, 0.f, 1.f);
    glm::vec3 base_direction_ =
        glm::normalize(glm::vec3(-0.3f, -1.f, -0.2f));
    glm::vec3 direction_ = glm::vec3(-0.3f, -1.f, -0.2f);
    glm::vec3 color_ = glm::vec3(1.f);
};
