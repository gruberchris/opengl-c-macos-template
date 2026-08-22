#pragma once

#include <cglm/cglm.h>

typedef enum ProjectionMode {
    PROJECTION_PERSPECTIVE,
    PROJECTION_ORTHOGRAPHIC
} ProjectionMode;

/// Camera - manages view and projection matrices.
/// Supports both Perspective (3D) and Orthographic (2D) projection modes.
/// Plain value type: no GL resources, so no Destroy function is needed.
typedef struct Camera {
    // Camera attributes
    vec3 position;
    vec3 front;
    vec3 up;
    vec3 right;
    vec3 worldUp;

    // Euler angles
    float pitch;
    float yaw;

    // Projection
    ProjectionMode mode;
    mat4 projection;

    // Perspective params
    float fov;
    float aspectRatio;
    float nearPlane;
    float farPlane;

    // Orthographic params
    float orthoLeft, orthoRight, orthoBottom, orthoTop;
    float orthoNear, orthoFar;
} Camera;

void CameraInit(Camera *camera, float fov, float aspectRatio, float nearPlane, float farPlane);

// Projection mode
void CameraSetPerspective(Camera *camera, float fov, float aspectRatio, float nearPlane, float farPlane);
void CameraSetOrthographic(Camera *camera, float left, float right, float bottom, float top,
                           float nearPlane, float farPlane);

// Camera transform
void CameraSetPosition(Camera *camera, vec3 position);
void CameraSetRotation(Camera *camera, float pitch, float yaw);
void CameraLookAt(Camera *camera, vec3 target, vec3 up);

// Matrices (written to out)
void CameraGetViewMatrix(Camera *camera, mat4 out);
void CameraGetProjectionMatrix(Camera *camera, mat4 out);

// Update aspect ratio (useful for window resize)
void CameraUpdateAspectRatio(Camera *camera, float aspectRatio);
