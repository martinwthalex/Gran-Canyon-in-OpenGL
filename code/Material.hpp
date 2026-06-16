/**
 * @file Material.hpp
 * @brief Define los parametros de material usados por los shaders
 */
#pragma once

/**
 * @brief Agrupa los parametros de iluminacion de una superficie
 *
 * El material se carga desde el archivo de escena y se envia al shader como
 * uniforms. Se usa en terreno y mallas opacas.
 */
class Material
{
public:
    float ambient = 0.18f;
    float specular_strength = 0.35f;
    float shininess = 32.f;

    /**
     * @brief Indica si los valores son validos para el shader
     */
    bool is_valid() const
    {
        return
            ambient >= 0.f &&
            specular_strength >= 0.f &&
            shininess > 0.f;
    }
};
