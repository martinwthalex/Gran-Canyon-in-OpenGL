#pragma once

#include "Color.hpp"
#include "Color_Buffer.hpp"
#include <glad/gl.h>
#include <memory>
#include <SOIL2.h>
#include <string>
#include <SDL3/SDL.h>

namespace udit
{

    GLuint compile_shaders        (const std::string & vertex_shader_code, const std::string & fragment_shader_code);
    void   show_compilation_error (GLuint  shader_id);
    void   show_linkage_error     (GLuint program_id);

    template< typename COLOR_FORMAT >
    std::unique_ptr< Color_Buffer< COLOR_FORMAT > > load_image (const std::string & image_path)
    {
        // Se carga la imagen del archivo:

        int image_width    = 0;
        int image_height   = 0;
        int image_channels = 0;

        uint8_t * loaded_pixels = SOIL_load_image
        (
            image_path.c_str (),
           &image_width, 
           &image_height, 
           &image_channels,
            SOIL_LOAD_L
        );

        // Si loaded_pixels no es nullptr, la imagen se ha podido cargar correctamente:

        if (loaded_pixels)
        {
            auto image = std::make_unique< Color_Buffer< COLOR_FORMAT > > (image_width, image_height);
            
            // Se copian los bytes de un buffer a otro directamente:

            std::copy_n
            (
                loaded_pixels, 
                size_t(image_width) * size_t(image_height) * sizeof(COLOR_FORMAT),
                reinterpret_cast< uint8_t * >(image->colors ())
            );

            // Se libera la memoria que reservó SOIL2 para cargar la imagen:

            SOIL_free_image_data (loaded_pixels);

            return image;
        }

        return nullptr;
    }

    template< typename COLOR_FORMAT >
    GLuint create_texture_2d (const std::string & texture_path)
    {
        auto image = load_image< COLOR_FORMAT > (texture_path);

        if (image)
        {
            GLuint texture_id;

            glEnable      (GL_TEXTURE_2D );
            glGenTextures (1, &texture_id);
            glBindTexture (GL_TEXTURE_2D, texture_id);

            glTexParameteri (GL_TEXTURE_2D, GL_TEXTURE_WRAP_S,     GL_CLAMP_TO_EDGE);
            glTexParameteri (GL_TEXTURE_2D, GL_TEXTURE_WRAP_T,     GL_CLAMP_TO_EDGE);
            glTexParameteri (GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
            glTexParameteri (GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

            glTexImage2D
            (
                GL_TEXTURE_2D,
                0,
                GL_R8,
                image->get_width  (),
                image->get_height (),
                0,
                GL_RED,
                GL_UNSIGNED_BYTE,
                image->colors ()
            );

            glGenerateMipmap (GL_TEXTURE_2D);

            return texture_id;
        }

        return -1;
    }

    // Funcion para cargar texturas en rgb

    inline GLuint create_texture_2d_rgb(const std::string& texture_path)
    {
        int w = 0, h = 0, channels = 0;

        unsigned char* pixels = SOIL_load_image(
            texture_path.c_str(),
            &w, &h, &channels,
            SOIL_LOAD_RGB
        );

        if (!pixels)
            return 0;

        GLuint tex = 0;
        glGenTextures(1, &tex);
        glBindTexture(GL_TEXTURE_2D, tex);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        glTexImage2D(
            GL_TEXTURE_2D,
            0,
            GL_RGB8,
            w, h,
            0,
            GL_RGB,
            GL_UNSIGNED_BYTE,
            pixels
        );

        glGenerateMipmap(GL_TEXTURE_2D);
        SOIL_free_image_data(pixels);

        return tex;
    }

    // Funcion para cargar texturas en rgba

    inline GLuint create_texture_2d_rgba(const std::string& texture_path)
    {
        int w = 0, h = 0, ch = 0;
        unsigned char* pixels = SOIL_load_image(texture_path.c_str(), &w, &h, &ch, SOIL_LOAD_RGBA);
        if (!pixels) return 0;

        GLuint tex = 0;
        glGenTextures(1, &tex);
        glBindTexture(GL_TEXTURE_2D, tex);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, pixels);
        glGenerateMipmap(GL_TEXTURE_2D);

        SOIL_free_image_data(pixels);
        return tex;
    }
    
    // Funcion para cargar cubemap con todas sus caras

    inline GLuint create_cubemap(
        const std::string& dir,
        const std::string& bk, // 0
        const std::string& lf, // 1
        const std::string& ft, // 2
        const std::string& rt, // 3
        const std::string& up, // 4
        const std::string& dn  // 5
    )
    {
        const std::string faces[6] = {
            dir + "/" + bk,
            dir + "/" + lf,
            dir + "/" + ft,
            dir + "/" + rt,
            dir + "/" + up,
            dir + "/" + dn
        };

        static const GLenum targets[6] = {
            GL_TEXTURE_CUBE_MAP_NEGATIVE_Z, // 0
            GL_TEXTURE_CUBE_MAP_NEGATIVE_X, // 1
            GL_TEXTURE_CUBE_MAP_POSITIVE_Z, // 2
            GL_TEXTURE_CUBE_MAP_POSITIVE_X, // 3
            GL_TEXTURE_CUBE_MAP_POSITIVE_Y, // 4
            GL_TEXTURE_CUBE_MAP_NEGATIVE_Y  // 5
        };

        GLuint tex = 0;
        glGenTextures(1, &tex);
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_CUBE_MAP, tex);

        glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);

        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

        for (int i = 0; i < 6; ++i)
        {
            int w = 0, h = 0, ch = 0;
            unsigned char* pixels = SOIL_load_image(faces[i].c_str(), &w, &h, &ch, SOIL_LOAD_RGBA);
            SDL_Log("cubemap face: %s", faces[i].c_str());
            
            if (!pixels)
            {
                SDL_Log("FAILED cubemap face: %s", faces[i].c_str());
                glDeleteTextures(1, &tex);
                glBindTexture(GL_TEXTURE_CUBE_MAP, 0);
                glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
                return 0;
            }

            glTexImage2D(targets[i], 0, GL_RGBA, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, pixels);
            SOIL_free_image_data(pixels);
        }

        glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
        glBindTexture(GL_TEXTURE_CUBE_MAP, 0);
        return tex;
    }

}
