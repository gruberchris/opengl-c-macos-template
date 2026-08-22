#pragma once

#include <glad/gl.h>
#include <stdbool.h>

/// Texture - owns an OpenGL texture object loaded from an image file.
/// Acquire with TextureInit, release with TextureDestroy.
typedef struct Texture {
    GLuint id;
    int width, height, channels;
} Texture;

/// Loads the image at path into a new GL texture.
/// Returns false (and leaves *texture zeroed) on failure.
bool TextureInit(Texture *texture, const char *path);
void TextureDestroy(Texture *texture);

void TextureBind(const Texture *texture, unsigned int slot);
void TextureUnbind(void);
