// ============================================================
// TEXTURE.CPP
// ------------------------------------------------------------
//  Õ„Ì· „·›«  «·’Ê— »«” Œœ«„ stb_image
// Ê≈‰‘«¡ OpenGL Texture Ã«Â“… ··—”„.
//
// loadTexture()
// ============================================================


#include "Texture.h"

#include <glad/glad.h>
#include <stb_image.h>

#include <iostream>
#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>
unsigned int loadTexture(const char* path)
{
    unsigned int texture;

    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);

    glTexParameteri(
        GL_TEXTURE_2D,
        GL_TEXTURE_WRAP_S,
        GL_CLAMP_TO_EDGE);

    glTexParameteri(
        GL_TEXTURE_2D,
        GL_TEXTURE_WRAP_T,
        GL_CLAMP_TO_EDGE);

    glTexParameteri(
        GL_TEXTURE_2D,
        GL_TEXTURE_MAG_FILTER,
        GL_LINEAR);

    stbi_set_flip_vertically_on_load(true);

    int width;
    int height;
    int channels;

    unsigned char* data =
        stbi_load(
            path,
            &width,
            &height,
            &channels,
            0);

    if (!data)
    {
        std::cout
            << "Failed to load texture: "
            << path
            << std::endl;

        return 0;
    }

    GLenum format =
        channels == 4
        ? GL_RGBA
        : GL_RGB;

    glTexImage2D(
        GL_TEXTURE_2D,
        0,
        format,
        width,
        height,
        0,
        format,
        GL_UNSIGNED_BYTE,
        data);

    glGenerateMipmap(GL_TEXTURE_2D);

    stbi_image_free(data);

    return texture;
}