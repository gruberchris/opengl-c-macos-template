#include "engine/Shader.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/// Reads a whole file into a malloc'd, NUL-terminated buffer (caller frees).
/// Returns NULL on failure.
static char *ReadFile(const char *filepath) {
    FILE *file = fopen(filepath, "rb");
    if (!file) {
        fprintf(stderr, "ERROR::SHADER::FILE_NOT_FOUND: %s\n", filepath);
        return NULL;
    }

    fseek(file, 0, SEEK_END);
    const long size = ftell(file);
    fseek(file, 0, SEEK_SET);
    if (size < 0) {
        fclose(file);
        return NULL;
    }

    char *buffer = malloc((size_t)size + 1);
    if (!buffer) {
        fclose(file);
        return NULL;
    }

    const size_t read = fread(buffer, 1, (size_t)size, file);
    fclose(file);
    buffer[read] = '\0';
    return buffer;
}

static void CheckCompileErrors(const GLuint shader, const GLenum type) {
    GLint success;
    GLchar infoLog[1024];
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(shader, sizeof(infoLog), NULL, infoLog);
        fprintf(stderr, "ERROR::SHADER::COMPILATION_FAILED\nType: %s\n%s\n",
                type == GL_VERTEX_SHADER ? "VERTEX" : "FRAGMENT", infoLog);
    }
}

static bool CheckLinkErrors(const GLuint program) {
    GLint success;
    GLchar infoLog[1024];
    glGetProgramiv(program, GL_LINK_STATUS, &success);
    if (!success) {
        glGetProgramInfoLog(program, sizeof(infoLog), NULL, infoLog);
        fprintf(stderr, "ERROR::SHADER::PROGRAM::LINKING_FAILED\n%s\n", infoLog);
        return false;
    }
    return true;
}

static GLuint CompileShader(const char *source, const GLenum type) {
    const GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &source, NULL);
    glCompileShader(shader);
    CheckCompileErrors(shader, type);
    return shader;
}

bool ShaderInit(Shader *shader, const char *vertexPath, const char *fragmentPath) {
    memset(shader, 0, sizeof(*shader));

    char *vertexCode = ReadFile(vertexPath);
    char *fragmentCode = ReadFile(fragmentPath);
    if (!vertexCode || !fragmentCode) {
        free(vertexCode);
        free(fragmentCode);
        return false;
    }

    const GLuint vertex = CompileShader(vertexCode, GL_VERTEX_SHADER);
    const GLuint fragment = CompileShader(fragmentCode, GL_FRAGMENT_SHADER);
    free(vertexCode);
    free(fragmentCode);

    // Link program
    const GLuint program = glCreateProgram();
    glAttachShader(program, vertex);
    glAttachShader(program, fragment);
    glLinkProgram(program);
    const bool linked = CheckLinkErrors(program);

    // Shaders are linked, we can delete them now
    glDeleteShader(vertex);
    glDeleteShader(fragment);

    if (!linked) {
        glDeleteProgram(program);
        return false;
    }

    shader->program = program;
    return true;
}

void ShaderDestroy(Shader *shader) {
    if (shader->program != 0) {
        glDeleteProgram(shader->program);
        shader->program = 0;
    }
}

void ShaderUse(const Shader *shader) {
    glUseProgram(shader->program);
}

void ShaderSetBool(const Shader *shader, const char *name, const bool value) {
    glUniform1i(glGetUniformLocation(shader->program, name), (int)value);
}

void ShaderSetInt(const Shader *shader, const char *name, const int value) {
    glUniform1i(glGetUniformLocation(shader->program, name), value);
}

void ShaderSetFloat(const Shader *shader, const char *name, const float value) {
    glUniform1f(glGetUniformLocation(shader->program, name), value);
}

void ShaderSetVec3(const Shader *shader, const char *name, vec3 value) {
    glUniform3f(glGetUniformLocation(shader->program, name), value[0], value[1], value[2]);
}

void ShaderSetVec4(const Shader *shader, const char *name, vec4 value) {
    glUniform4f(glGetUniformLocation(shader->program, name), value[0], value[1], value[2], value[3]);
}

void ShaderSetMat4(const Shader *shader, const char *name, mat4 value) {
    glUniformMatrix4fv(glGetUniformLocation(shader->program, name), 1, GL_FALSE, (const GLfloat *)value);
}
