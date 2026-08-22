#include "engine/Camera.h"

static void UpdateCameraVectors(Camera *camera) {
    vec3 front;
    front[0] = cosf(glm_rad(camera->yaw)) * cosf(glm_rad(camera->pitch));
    front[1] = sinf(glm_rad(camera->pitch));
    front[2] = sinf(glm_rad(camera->yaw)) * cosf(glm_rad(camera->pitch));
    glm_vec3_normalize_to(front, camera->front);

    glm_vec3_crossn(camera->front, camera->worldUp, camera->right);
    glm_vec3_crossn(camera->right, camera->front, camera->up);
}

void CameraInit(Camera *camera, const float fov, const float aspectRatio,
                const float nearPlane, const float farPlane) {
    glm_vec3_copy((vec3){0.0f, 0.0f, 3.0f}, camera->position);
    glm_vec3_copy((vec3){0.0f, 0.0f, -1.0f}, camera->front);
    glm_vec3_copy((vec3){0.0f, 1.0f, 0.0f}, camera->up);
    glm_vec3_copy((vec3){1.0f, 0.0f, 0.0f}, camera->right);
    glm_vec3_copy((vec3){0.0f, 1.0f, 0.0f}, camera->worldUp);

    camera->pitch = 0.0f;
    camera->yaw = -90.0f;

    camera->orthoLeft = -1.0f;
    camera->orthoRight = 1.0f;
    camera->orthoBottom = -1.0f;
    camera->orthoTop = 1.0f;
    camera->orthoNear = -1.0f;
    camera->orthoFar = 1.0f;

    UpdateCameraVectors(camera);
    CameraSetPerspective(camera, fov, aspectRatio, nearPlane, farPlane);
}

void CameraSetPerspective(Camera *camera, const float fov, const float aspectRatio,
                          const float nearPlane, const float farPlane) {
    camera->mode = PROJECTION_PERSPECTIVE;
    camera->fov = fov;
    camera->aspectRatio = aspectRatio;
    camera->nearPlane = nearPlane;
    camera->farPlane = farPlane;
    glm_perspective(glm_rad(fov), aspectRatio, nearPlane, farPlane, camera->projection);
}

void CameraSetOrthographic(Camera *camera, const float left, const float right,
                           const float bottom, const float top,
                           const float nearPlane, const float farPlane) {
    camera->mode = PROJECTION_ORTHOGRAPHIC;
    camera->orthoLeft = left;
    camera->orthoRight = right;
    camera->orthoBottom = bottom;
    camera->orthoTop = top;
    camera->orthoNear = nearPlane;
    camera->orthoFar = farPlane;
    glm_ortho(left, right, bottom, top, nearPlane, farPlane, camera->projection);
}

void CameraSetPosition(Camera *camera, vec3 position) {
    glm_vec3_copy(position, camera->position);
}

void CameraSetRotation(Camera *camera, const float pitch, const float yaw) {
    camera->pitch = pitch;
    camera->yaw = yaw;
    UpdateCameraVectors(camera);
}

void CameraLookAt(Camera *camera, vec3 target, vec3 up) {
    glm_vec3_sub(target, camera->position, camera->front);
    glm_vec3_normalize(camera->front);
    glm_vec3_crossn(camera->front, up, camera->right);
    glm_vec3_crossn(camera->right, camera->front, camera->up);
}

void CameraGetViewMatrix(Camera *camera, mat4 out) {
    vec3 center;
    glm_vec3_add(camera->position, camera->front, center);
    glm_lookat(camera->position, center, camera->up, out);
}

void CameraGetProjectionMatrix(Camera *camera, mat4 out) {
    glm_mat4_copy(camera->projection, out);
}

void CameraUpdateAspectRatio(Camera *camera, const float aspectRatio) {
    if (camera->mode == PROJECTION_PERSPECTIVE) {
        CameraSetPerspective(camera, camera->fov, aspectRatio, camera->nearPlane, camera->farPlane);
    } else {
        // For orthographic, adjust based on aspect ratio
        const float halfHeight = (camera->orthoTop - camera->orthoBottom) * 0.5f;
        const float halfWidth = halfHeight * aspectRatio;
        CameraSetOrthographic(camera, -halfWidth, halfWidth, -halfHeight, halfHeight,
                              camera->orthoNear, camera->orthoFar);
    }
}
