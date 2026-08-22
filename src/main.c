#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <cglm/cglm.h>

#include "engine/Shader.h"
#include "engine/Mesh.h"
#include "engine/Camera.h"

#include <stdbool.h>
#include <stdio.h>

// Window settings
#define SCR_WIDTH 1024
#define SCR_HEIGHT 768

// Camera
static Camera camera;
static bool cameraReady = false;

// Timing
static float deltaTime = 0.0f;
static float lastFrame = 0.0f;

// Function declarations
static void framebuffer_size_callback(GLFWwindow *window, int width, int height);
static void processInput(GLFWwindow *window);

int main(void) {
    // Initialize GLFW
    if (!glfwInit()) {
        fprintf(stderr, "Failed to initialize GLFW\n");
        return -1;
    }

    // Configure GLFW (OpenGL 4.1 core — the highest version macOS supports)
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

#ifdef __APPLE__
    // Required on macOS for core profile contexts of 3.2+
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    // Create window
    GLFWwindow *window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "OpenGL C Template", NULL, NULL);
    if (!window) {
        fprintf(stderr, "Failed to create GLFW window\n");
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    // Load OpenGL function pointers with GLAD
    const int gladVersion = gladLoadGL(glfwGetProcAddress);
    if (gladVersion == 0) {
        fprintf(stderr, "Failed to initialize GLAD\n");
        glfwTerminate();
        return -1;
    }

    // Print OpenGL version
    printf("Loaded OpenGL %d.%d via GLAD\n", GLAD_VERSION_MAJOR(gladVersion), GLAD_VERSION_MINOR(gladVersion));
    printf("OpenGL Version: %s\n", glGetString(GL_VERSION));
    printf("Renderer: %s\n", glGetString(GL_RENDERER));

    // Enable depth testing
    glEnable(GL_DEPTH_TEST);

    // Acquire resources; every *Init/Create below is paired with a *Destroy before glfwTerminate
    Shader shader;
    if (!ShaderInit(&shader, "shaders/basic.vert", "shaders/basic.frag")) {
        fprintf(stderr, "Failed to create shader program\n");
        glfwTerminate();
        return -1;
    }
    Mesh cube = MeshCreateCube();

    // Create camera
    CameraInit(&camera, 45.0f, (float)SCR_WIDTH / (float)SCR_HEIGHT, 0.1f, 100.0f);
    CameraSetPosition(&camera, (vec3){0.0f, 0.0f, 3.0f});
    cameraReady = true;

    printf("\n=== Controls ===\n");
    printf("CTRL+Q: Quit application\n");
    printf("ESC: Also quits\n");
    printf("Close window: Quit\n");
    printf("\nRotating colored cube demo started!\n");

    // Game loop
    while (!glfwWindowShouldClose(window)) {
        // Calculate delta time
        const float currentFrame = (float)glfwGetTime();
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;
        (void)deltaTime;

        // Input
        processInput(window);

        // Render
        glClearColor(0.1f, 0.1f, 0.15f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // Use shader
        ShaderUse(&shader);

        // Create transformations
        mat4 model;
        glm_mat4_identity(model);
        glm_rotate(model, currentFrame * glm_rad(50.0f), (vec3){0.5f, 1.0f, 0.0f});

        mat4 view, projection;
        CameraGetViewMatrix(&camera, view);
        CameraGetProjectionMatrix(&camera, projection);

        // Set uniforms
        ShaderSetMat4(&shader, "model", model);
        ShaderSetMat4(&shader, "view", view);
        ShaderSetMat4(&shader, "projection", projection);

        // Draw cube
        MeshDraw(&cube);

        // Swap buffers and poll events
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // Release OpenGL resources before terminating GLFW
    MeshDestroy(&cube);
    ShaderDestroy(&shader);

    // Now safe to terminate GLFW - all OpenGL objects are destroyed
    glfwTerminate();
    printf("\nApplication closed cleanly. All resources released!\n");
    return 0;
}

static void framebuffer_size_callback(GLFWwindow *window, const int width, const int height) {
    (void)window;
    glViewport(0, 0, width, height);
    if (cameraReady && height > 0) {
        CameraUpdateAspectRatio(&camera, (float)width / (float)height);
    }
}

static void processInput(GLFWwindow *window) {
    // CTRL+Q to quit
    if ((glfwGetKey(window, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS ||
         glfwGetKey(window, GLFW_KEY_RIGHT_CONTROL) == GLFW_PRESS) &&
        glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, true);
    }

    // ESC to quit
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, true);
    }
}
