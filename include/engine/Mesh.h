#pragma once

#include <glad/gl.h>
#include <cglm/cglm.h>
#include <stddef.h>

typedef struct Vertex {
    vec3 position;
    vec3 color;
    vec2 texCoord;
} Vertex;

/// Mesh - owns a VAO/VBO/EBO triple.
/// Acquire with MeshInit (or a MeshCreate* factory), release with MeshDestroy.
typedef struct Mesh {
    GLuint vao, vbo, ebo;
    GLsizei indexCount;
} Mesh;

void MeshInit(Mesh *mesh, const Vertex *vertices, size_t vertexCount,
              const unsigned int *indices, size_t indexCount);
void MeshDestroy(Mesh *mesh);

void MeshDraw(const Mesh *mesh);

// Factory functions for common shapes (caller owns the result)
Mesh MeshCreateCube(void);
Mesh MeshCreateQuad(void);
