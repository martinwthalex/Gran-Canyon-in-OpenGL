/**
 * @file Color_Buffer.hpp
 * @brief Declara un buffer generico de color en CPU
 */
#pragma once

#include <vector>

namespace udit
{

    /**
     * @brief Contenedor simple de pixeles usado al cargar imagenes
     */
    template< typename COLOR >
    class Color_Buffer
    {
    public:

        using Color = COLOR;

    private:

        unsigned width;
        unsigned height;

        std::vector< Color > buffer;

    public:

        /**
         * @brief Crea un buffer con anchura y altura indicadas
         */
        Color_Buffer(unsigned width, unsigned height) 
        :
            width (width ), 
            height(height),
            buffer(width * height)
        {
        }

        /**
         * @brief Devuelve el ancho del buffer
         */
        unsigned get_width () const
        {
            return width;
        }

        /**
         * @brief Devuelve el alto del buffer
         */
        unsigned get_height () const
        {
            return height;
        }

        /**
         * @brief Devuelve acceso mutable al primer pixel
         */
        Color * colors ()
        {
            return buffer.data ();
        }

        /**
         * @brief Devuelve acceso constante al primer pixel
         */
        const Color * colors () const
        {
            return buffer.data ();
        }

        /**
         * @brief Devuelve un pixel por offset lineal
         */
        Color & get (unsigned offset)
        {
            return buffer[offset];
        }

        /**
         * @brief Devuelve un pixel constante por offset lineal
         */
        const Color & get (unsigned offset) const
        {
            return buffer[offset];
        }

        /**
         * @brief Escribe un pixel por offset lineal
         */
        void set (unsigned offset, const Color & color)
        {
            buffer[offset] = color;
        }

    };

}
