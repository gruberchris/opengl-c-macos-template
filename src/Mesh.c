#include "engine/Mesh.h"

#include <stddef.h>

void MeshInit(Mesh *mesh, const Vertex *vertices, const size_t vertexCount,
              const unsigned int *indices, const size_t indexCount) {
    mesh->indexCount = (GLsizei)indexCount;

    glGenVertexArrays(1, &mesh->vao);
    glGenBuffers(1, &mesh->vbo);
    glGenBuffers(1, &mesh->ebo);

    glBindVertexArray(mesh->vao);

    glBindBuffer(GL_ARRAY_BUFFER, mesh->vbo);
    glBufferData(GL_ARRAY_BUFFER, (GLsizeiptr)(vertexCount * sizeof(Vertex)), vertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, mesh->ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, (GLsizeiptr)(indexCount * sizeof(unsigned int)), indices, GL_STATIC_DRAW);

    // Position attribute (location = 0)
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (const void *)offsetof(Vertex, position));

    // Color attribute (location = 1)
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (const void *)offsetof(Vertex, color));

    // Texture coordinate attribute (location = 2)
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (const void *)offsetof(Vertex, texCoord));

    glBindVertexArray(0);
}

void MeshDestroy(Mesh *mesh) {
    if (mesh->vao != 0) {
        glDeleteVertexArrays(1, &mesh->vao);
        glDeleteBuffers(1, &mesh->vbo);
        glDeleteBuffers(1, &mesh->ebo);
        mesh->vao = 0;
        mesh->vbo = 0;
        mesh->ebo = 0;
        mesh->indexCount = 0;
    }
}

void MeshDraw(const Mesh *mesh) {
    glBindVertexArray(mesh->vao);
    glDrawElements(GL_TRIANGLES, mesh->indexCount, GL_UNSIGNED_INT, NULL);
    glBindVertexArray(0);
}

Mesh MeshCreateCube(void) {
    static const Vertex vertices[] = {
        // Front face (red-ish tint)
        {{-0.5f, -0.5f,  0.5f}, {1.0f, 0.2f, 0.2f}, {0.0f, 0.0f}},
        {{ 0.5f, -0.5f,  0.5f}, {1.0f, 0.2f, 0.2f}, {1.0f, 0.0f}},
        {{ 0.5f,  0.5f,  0.5f}, {1.0f, 0.2f, 0.2f}, {1.0f, 1.0f}},
        {{-0.5f,  0.5f,  0.5f}, {1.0f, 0.2f, 0.2f}, {0.0f, 1.0f}},

        // Back face (green-ish tint)
        {{ 0.5f, -0.5f, -0.5f}, {0.2f, 1.0f, 0.2f}, {0.0f, 0.0f}},
        {{-0.5f, -0.5f, -0.5f}, {0.2f, 1.0f, 0.2f}, {1.0f, 0.0f}},
        {{-0.5f,  0.5f, -0.5f}, {0.2f, 1.0f, 0.2f}, {1.0f, 1.0f}},
        {{ 0.5f,  0.5f, -0.5f}, {0.2f, 1.0f, 0.2f}, {0.0f, 1.0f}},

        // Top face (blue-ish tint)
        {{-0.5f,  0.5f,  0.5f}, {0.2f, 0.2f, 1.0f}, {0.0f, 0.0f}},
        {{ 0.5f,  0.5f,  0.5f}, {0.2f, 0.2f, 1.0f}, {1.0f, 0.0f}},
        {{ 0.5f,  0.5f, -0.5f}, {0.2f, 0.2f, 1.0f}, {1.0f, 1.0f}},
        {{-0.5f,  0.5f, -0.5f}, {0.2f, 0.2f, 1.0f}, {0.0f, 1.0f}},

        // Bottom face (yellow-ish tint)
        {{-0.5f, -0.5f, -0.5f}, {1.0f, 1.0f, 0.2f}, {0.0f, 0.0f}},
        {{ 0.5f, -0.5f, -0.5f}, {1.0f, 1.0f, 0.2f}, {1.0f, 0.0f}},
        {{ 0.5f, -0.5f,  0.5f}, {1.0f, 1.0f, 0.2f}, {1.0f, 1.0f}},
        {{-0.5f, -0.5f,  0.5f}, {1.0f, 1.0f, 0.2f}, {0.0f, 1.0f}},

        // Right face (magenta-ish tint)
        {{ 0.5f, -0.5f,  0.5f}, {1.0f, 0.2f, 1.0f}, {0.0f, 0.0f}},
        {{ 0.5f, -0.5f, -0.5f}, {1.0f, 0.2f, 1.0f}, {1.0f, 0.0f}},
        {{ 0.5f,  0.5f, -0.5f}, {1.0f, 0.2f, 1.0f}, {1.0f, 1.0f}},
        {{ 0.5f,  0.5f,  0.5f}, {1.0f, 0.2f, 1.0f}, {0.0f, 1.0f}},

        // Left face (cyan-ish tint)
        {{-0.5f, -0.5f, -0.5f}, {0.2f, 1.0f, 1.0f}, {0.0f, 0.0f}},
        {{-0.5f, -0.5f,  0.5f}, {0.2f, 1.0f, 1.0f}, {1.0f, 0.0f}},
        {{-0.5f,  0.5f,  0.5f}, {0.2f, 1.0f, 1.0f}, {1.0f, 1.0f}},
        {{-0.5f,  0.5f, -0.5f}, {0.2f, 1.0f, 1.0f}, {0.0f, 1.0f}}
    };

    static const unsigned int indices[] = {
        0,  1,  2,   2,  3,  0,   // Front
        4,  5,  6,   6,  7,  4,   // Back
        8,  9,  10,  10, 11, 8,   // Top
        12, 13, 14,  14, 15, 12,  // Bottom
        16, 17, 18,  18, 19, 16,  // Right
        20, 21, 22,  22, 23, 20   // Left
    };

    Mesh mesh;
    MeshInit(&mesh, vertices, sizeof(vertices) / sizeof(vertices[0]),
             indices, sizeof(indices) / sizeof(indices[0]));
    return mesh;
}

Mesh MeshCreateQuad(void) {
    static const Vertex vertices[] = {
        {{-0.5f, -0.5f, 0.0f}, {1.0f, 1.0f, 1.0f}, {0.0f, 0.0f}},
        {{ 0.5f, -0.5f, 0.0f}, {1.0f, 1.0f, 1.0f}, {1.0f, 0.0f}},
        {{ 0.5f,  0.5f, 0.0f}, {1.0f, 1.0f, 1.0f}, {1.0f, 1.0f}},
        {{-0.5f,  0.5f, 0.0f}, {1.0f, 1.0f, 1.0f}, {0.0f, 1.0f}}
    };

    static const unsigned int indices[] = {
        0, 1, 2,
        2, 3, 0
    };

    Mesh mesh;
    MeshInit(&mesh, vertices, sizeof(vertices) / sizeof(vertices[0]),
             indices, sizeof(indices) / sizeof(indices[0]));
    return mesh;
}
