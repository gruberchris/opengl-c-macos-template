#pragma once

#include <glad/gl.h>
#include <cglm/cglm.h>
#include <stdbool.h>

/// Shader - owns an OpenGL shader program.
/// Acquire with ShaderInit, release with ShaderDestroy. Every successful
/// Init must be paired with exactly one Destroy.
typedef struct Shader {
    GLuint program;
} Shader;

/// Compiles and links a program from the two shader files.
/// Returns false (and leaves *shader zeroed) on failure.
bool ShaderInit(Shader *shader, const char *vertexPath, const char *fragmentPath);
void ShaderDestroy(Shader *shader);

void ShaderUse(const Shader *shader);

// Uniform setters
void ShaderSetBool(const Shader *shader, const char *name, bool value);
void ShaderSetInt(const Shader *shader, const char *name, int value);
void ShaderSetFloat(const Shader *shader, const char *name, float value);
void ShaderSetVec3(const Shader *shader, const char *name, vec3 value);
void ShaderSetVec4(const Shader *shader, const char *name, vec4 value);
void ShaderSetMat4(const Shader *shader, const char *name, mat4 value);
