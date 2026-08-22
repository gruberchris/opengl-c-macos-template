#include "engine/Texture.h"

#include <stdio.h>
#include <string.h>

// Define STB_IMAGE_IMPLEMENTATION only once in this translation unit
#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

bool TextureInit(Texture *texture, const char *path) {
    memset(texture, 0, sizeof(*texture));

    stbi_set_flip_vertically_on_load(true);

    unsigned char *data = stbi_load(path, &texture->width, &texture->height, &texture->channels, 0);
    if (!data) {
        fprintf(stderr, "ERROR::TEXTURE::FAILED_TO_LOAD: %s\n", path);
        fprintf(stderr, "STB Error: %s\n", stbi_failure_reason());
        return false;
    }

    GLenum format = GL_RGB;
    if (texture->channels == 1)
        format = GL_RED;
    else if (texture->channels == 3)
        format = GL_RGB;
    else if (texture->channels == 4)
        format = GL_RGBA;

    glGenTextures(1, &texture->id);
    glBindTexture(GL_TEXTURE_2D, texture->id);

    glTexImage2D(GL_TEXTURE_2D, 0, (GLint)format, texture->width, texture->height, 0, format,
                 GL_UNSIGNED_BYTE, data);
    glGenerateMipmap(GL_TEXTURE_2D);

    // Set texture parameters
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    stbi_image_free(data);
    return true;
}

void TextureDestroy(Texture *texture) {
    if (texture->id != 0) {
        glDeleteTextures(1, &texture->id);
        texture->id = 0;
        texture->width = 0;
        texture->height = 0;
        texture->channels = 0;
    }
}

void TextureBind(const Texture *texture, const unsigned int slot) {
    glActiveTexture(GL_TEXTURE0 + slot);
    glBindTexture(GL_TEXTURE_2D, texture->id);
}

void TextureUnbind(void) {
    glBindTexture(GL_TEXTURE_2D, 0);
}
