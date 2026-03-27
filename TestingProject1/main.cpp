//#define GLM_ENABLE_EXPERIMENTAL
//#include <glad/glad.h>
//#include <GLFW/glfw3.h>
//#include <glm/glm.hpp>
//#include <glm/gtc/matrix_transform.hpp>
//#include <glm/gtc/type_ptr.hpp>
//#include <iostream>
//#include <cmath>
//
//#include "shader.h"
//#include "camera.h"
//
//// --- Global Variables ---
//const unsigned int SCR_WIDTH = 1200;
//const unsigned int SCR_HEIGHT = 800;
//
//// Camera Initial Setup (Bird's Eye View type position)
//Camera camera(glm::vec3(0.0f, 15.0f, 30.0f), glm::vec3(0.0f, 1.0f, 0.0f), -90.0f, -20.0f);
//
//bool firstMouse = true;
//float lastX = SCR_WIDTH / 2.0f;
//float lastY = SCR_HEIGHT / 2.0f;
//
//float deltaTime = 0.0f;
//float lastFrame = 0.0f;
//float fanAngle = 0.0f;
//float orbitAngle = 0.0f; // For Key F rotation
//
//// --- Lighting State Toggles ---
//bool dirLightOn = true;    // Key 1
//bool pointLightOn = true;  // Key 2
//bool spotLightOn = true;   // Key 3
//bool ambOn = true;         // Key 5
//bool diffOn = true;        // Key 6
//bool specOn = true;        // Key 7
//
//bool keyProcessed[10] = { false }; // To prevent flickering on key press
//
//// --- Function Prototypes ---
//void framebuffer_size_callback(GLFWwindow* window, int width, int height);
//void mouse_callback(GLFWwindow* window, double xpos, double ypos);
//void scroll_callback(GLFWwindow* window, double xoffset, double yoffset);
//void processInput(GLFWwindow* window);
//glm::mat4 myRotate(glm::mat4 model, float angle, glm::vec3 axis);
//
//// Drawing Helper Functions
//void drawCube(Shader& shader, unsigned int VAO, glm::mat4 model, glm::vec3 color, glm::vec3 emissive = glm::vec3(0.0f));
//
//// Scene Functions
//void renderScene(Shader& shader, unsigned int cubeVAO);
//// (?????? ????????? ???? ???? ???, ???? ???? ?????????????? ???)
//void drawFloorAndWalls(Shader& shader, unsigned int cubeVAO);
//void drawPillar(Shader& shader, unsigned int cubeVAO, glm::vec3 position);
//void drawTicketCounter(Shader& shader, unsigned int cubeVAO, glm::vec3 position);
//void drawQueueRail(Shader& shader, unsigned int cubeVAO, glm::vec3 position);
//void drawBench(Shader& shader, unsigned int cubeVAO, glm::vec3 position);
//void drawPerson(Shader& shader, unsigned int cubeVAO, glm::vec3 position, glm::vec3 shirtColor);
//void drawTicketRoof(Shader& shader, unsigned int cubeVAO);
//void drawPlatformAndTracks(Shader& shader, unsigned int cubeVAO);
//void drawCeilingFan(Shader& shader, unsigned int cubeVAO, glm::vec3 position);
//void drawLightSources(Shader& shader, unsigned int cubeVAO);
//
//// --- MAIN FUNCTION ---
//int main()
//{
//    glfwInit();
//    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
//    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
//    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
//
//    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "Railway Station - Advanced Controls", NULL, NULL);
//    if (window == NULL) {
//        std::cout << "Failed to create GLFW window" << std::endl;
//        glfwTerminate();
//        return -1;
//    }
//    glfwMakeContextCurrent(window);
//    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
//    glfwSetCursorPosCallback(window, mouse_callback);
//    glfwSetScrollCallback(window, scroll_callback);
//    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
//
//    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
//        std::cout << "Failed to initialize GLAD" << std::endl;
//        return -1;
//    }
//    glEnable(GL_DEPTH_TEST);
//
//    Shader ourShader("vertexShader.vs", "fragmentShader.fs");
//
//    // Cube Data
//    float cubeVertices[] = {
//        // positions          // normals
//        -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
//         0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
//         0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
//         0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
//        -0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
//        -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
//
//        -0.5f, -0.5f,  0.5f,  0.0f,  0.0f, 1.0f,
//         0.5f, -0.5f,  0.5f,  0.0f,  0.0f, 1.0f,
//         0.5f,  0.5f,  0.5f,  0.0f,  0.0f, 1.0f,
//         0.5f,  0.5f,  0.5f,  0.0f,  0.0f, 1.0f,
//        -0.5f,  0.5f,  0.5f,  0.0f,  0.0f, 1.0f,
//        -0.5f, -0.5f,  0.5f,  0.0f,  0.0f, 1.0f,
//
//        -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,
//        -0.5f,  0.5f, -0.5f, -1.0f,  0.0f,  0.0f,
//        -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,
//        -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,
//        -0.5f, -0.5f,  0.5f, -1.0f,  0.0f,  0.0f,
//        -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,
//
//         0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,
//         0.5f,  0.5f, -0.5f,  1.0f,  0.0f,  0.0f,
//         0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,
//         0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,
//         0.5f, -0.5f,  0.5f,  1.0f,  0.0f,  0.0f,
//         0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,
//
//        -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,
//         0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,
//         0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,
//         0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,
//        -0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,
//        -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,
//
//        -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,
//         0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,
//         0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,
//         0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,
//        -0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,
//        -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f
//    };
//
//    unsigned int cubeVAO, cubeVBO;
//    glGenVertexArrays(1, &cubeVAO);
//    glGenBuffers(1, &cubeVBO);
//    glBindVertexArray(cubeVAO);
//    glBindBuffer(GL_ARRAY_BUFFER, cubeVBO);
//    glBufferData(GL_ARRAY_BUFFER, sizeof(cubeVertices), cubeVertices, GL_STATIC_DRAW);
//    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
//    glEnableVertexAttribArray(0);
//    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
//    glEnableVertexAttribArray(1);
//
//    // Print Controls
//    std::cout << "========== CONTROLS ==========" << std::endl;
//    std::cout << "Move: W/S (Fwd/Bck), A/D (Left/Right), E/R (Up/Down)" << std::endl;
//    std::cout << "Rotate Camera: X (Pitch), Y (Yaw), Z (Roll)" << std::endl;
//    std::cout << "Look Around Point: Hold F" << std::endl;
//    std::cout << "Lights: 1(Dir), 2(Point), 3(Spot)" << std::endl;
//    std::cout << "Components: 5(Amb), 6(Diff), 7(Spec)" << std::endl;
//
//    while (!glfwWindowShouldClose(window))
//    {
//        float currentFrame = glfwGetTime();
//        deltaTime = currentFrame - lastFrame;
//        lastFrame = currentFrame;
//
//        fanAngle += 200.0f * deltaTime;
//        processInput(window);
//
//        glClearColor(0.1f, 0.1f, 0.15f, 1.0f);
//        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
//
//        ourShader.use();
//
//        // --- UPDATE LIGHTING UNIFORMS ---
//        ourShader.setBool("enableDirLight", dirLightOn);
//        ourShader.setBool("enablePointLight", pointLightOn);
//        ourShader.setBool("enableSpotLight", spotLightOn);
//        ourShader.setBool("enableAmbient", ambOn);
//        ourShader.setBool("enableDiffuse", diffOn);
//        ourShader.setBool("enableSpecular", specOn);
//
//        ourShader.setVec3("viewPos", camera.Position);
//
//        // Directional Light
//        ourShader.setVec3("lightDir", -0.2f, -1.0f, -0.3f);
//        ourShader.setVec3("lightColor", 1.0f, 1.0f, 1.0f);
//
//        // Point Lights
//        ourShader.setVec3("pointLightPos[0]", 0.0f, 4.0f, 0.0f); // Counter
//        ourShader.setVec3("pointLightPos[1]", 10.0f, 4.0f, 0.0f); // Waiting Room
//
//        // Spot Light (Attached to Camera)
//        ourShader.setVec3("spotLightPos", camera.Position);
//        ourShader.setVec3("spotLightDir", camera.Front);
//
//        // Camera Matrix
//        glm::mat4 projection = glm::perspective(glm::radians(camera.Zoom), (float)SCR_WIDTH / (float)SCR_HEIGHT, 0.1f, 100.0f);
//        glm::mat4 view = camera.GetViewMatrix();
//        ourShader.setMat4("projection", projection);
//        ourShader.setMat4("view", view);
//
//        renderScene(ourShader, cubeVAO);
//
//        glfwSwapBuffers(window);
//        glfwPollEvents();
//    }
//
//    glDeleteVertexArrays(1, &cubeVAO);
//    glDeleteBuffers(1, &cubeVBO);
//    glfwTerminate();
//    return 0;
//}
//
//// --- Custom Rotate Function (My version of glm::rotate) ---
//glm::mat4 myRotate(glm::mat4 model, float angle, glm::vec3 axis) {
//    float c = cos(angle);
//    float s = sin(angle);
//    float t = 1.0f - c;
//    glm::vec3 a = glm::normalize(axis);
//    float x = a.x, y = a.y, z = a.z;
//    glm::mat4 rot = glm::mat4(1.0f);
//
//    // Rodrigues Rotation Matrix Construction
//    rot[0][0] = t * x * x + c;      rot[0][1] = t * x * y + s * z;    rot[0][2] = t * x * z - s * y;
//    rot[1][0] = t * x * y - s * z;    rot[1][1] = t * y * y + c;      rot[1][2] = t * y * z + s * x;
//    rot[2][0] = t * x * z + s * y;    rot[2][1] = t * y * z - s * x;    rot[2][2] = t * z * z + c;
//
//    return model * rot;
//}
//
//void drawCube(Shader& shader, unsigned int VAO, glm::mat4 model, glm::vec3 color, glm::vec3 emissive) {
//    shader.setMat4("model", model);
//    shader.setVec3("objectColor", color);
//    shader.setVec3("emissiveColor", emissive);
//    glBindVertexArray(VAO);
//    glDrawArrays(GL_TRIANGLES, 0, 36);
//}
//
//void renderScene(Shader& shader, unsigned int cubeVAO) {
//    drawFloorAndWalls(shader, cubeVAO);
//    drawTicketCounter(shader, cubeVAO, glm::vec3(-7.5f, 0.0f, -4.0f));
//    drawTicketCounter(shader, cubeVAO, glm::vec3(-2.5f, 0.0f, -4.0f));
//    drawTicketRoof(shader, cubeVAO);
//    drawPlatformAndTracks(shader, cubeVAO);
//    drawPillar(shader, cubeVAO, glm::vec3(-10.0f, 2.0f, -4.5f));
//    drawPillar(shader, cubeVAO, glm::vec3(-5.0f, 2.0f, -4.5f));
//    drawPillar(shader, cubeVAO, glm::vec3(0.0f, 2.0f, -4.5f));
//    drawQueueRail(shader, cubeVAO, glm::vec3(-7.5f, 0.0f, -1.0f));
//    drawQueueRail(shader, cubeVAO, glm::vec3(-2.5f, 0.0f, -1.0f));
//    drawBench(shader, cubeVAO, glm::vec3(-12.0f, 0.0f, 0.0f));
//    drawPerson(shader, cubeVAO, glm::vec3(-7.5f, 0.0f, -1.5f), glm::vec3(0.8f, 0.2f, 0.2f));
//    drawPerson(shader, cubeVAO, glm::vec3(-2.5f, 0.0f, -2.0f), glm::vec3(0.2f, 0.2f, 0.8f));
//    drawCeilingFan(shader, cubeVAO, glm::vec3(-5.0f, 4.5f, 0.0f));
//    drawLightSources(shader, cubeVAO);
//}
//
//void drawLightSources(Shader& shader, unsigned int cubeVAO) {
//    if (pointLightOn) {
//        glm::mat4 model;
//        // Light 1 (Emissive)
//        model = glm::mat4(1.0f); model = glm::translate(model, glm::vec3(0.0f, 4.0f, 0.0f)); model = glm::scale(model, glm::vec3(0.3f));
//        drawCube(shader, cubeVAO, model, glm::vec3(1.0f), glm::vec3(1.0f, 1.0f, 1.0f));
//        // Light 2 (Emissive)
//        model = glm::mat4(1.0f); model = glm::translate(model, glm::vec3(10.0f, 4.0f, 0.0f)); model = glm::scale(model, glm::vec3(0.3f));
//        drawCube(shader, cubeVAO, model, glm::vec3(1.0f), glm::vec3(1.0f, 1.0f, 1.0f));
//    }
//}
//
//// Scene Drawing Implementations
//void drawFloorAndWalls(Shader& shader, unsigned int cubeVAO) {
//    glm::mat4 model;
//    model = glm::mat4(1.0f); model = glm::translate(model, glm::vec3(5.0f, -0.1f, 0.0f)); model = glm::scale(model, glm::vec3(40.0f, 0.2f, 20.0f));
//    drawCube(shader, cubeVAO, model, glm::vec3(0.4f, 0.4f, 0.45f));
//    model = glm::mat4(1.0f); model = glm::translate(model, glm::vec3(-5.0f, 2.5f, -5.0f)); model = glm::scale(model, glm::vec3(20.0f, 5.0f, 0.2f));
//    drawCube(shader, cubeVAO, model, glm::vec3(0.8f));
//    model = glm::mat4(1.0f); model = glm::translate(model, glm::vec3(-15.0f, 2.5f, 0.0f)); model = glm::scale(model, glm::vec3(0.2f, 5.0f, 20.0f));
//    drawCube(shader, cubeVAO, model, glm::vec3(0.7f));
//}
//void drawPillar(Shader& shader, unsigned int cubeVAO, glm::vec3 position) {
//    glm::mat4 model = glm::mat4(1.0f); model = glm::translate(model, position); model = glm::scale(model, glm::vec3(1.0f, 4.0f, 1.0f));
//    drawCube(shader, cubeVAO, model, glm::vec3(0.6f, 0.3f, 0.2f));
//}
//void drawTicketCounter(Shader& shader, unsigned int cubeVAO, glm::vec3 position) {
//    glm::mat4 model;
//    model = glm::mat4(1.0f); model = glm::translate(model, position + glm::vec3(0.0f, 0.5f, 0.0f)); model = glm::scale(model, glm::vec3(3.5f, 1.0f, 1.0f));
//    drawCube(shader, cubeVAO, model, glm::vec3(0.3f));
//    model = glm::mat4(1.0f); model = glm::translate(model, position + glm::vec3(0.0f, 1.5f, 0.0f)); model = glm::scale(model, glm::vec3(3.3f, 1.0f, 0.1f));
//    drawCube(shader, cubeVAO, model, glm::vec3(0.6f, 0.8f, 1.0f));
//    // Emissive Sign
//    model = glm::mat4(1.0f); model = glm::translate(model, position + glm::vec3(0.0f, 2.5f, 0.1f)); model = glm::scale(model, glm::vec3(1.5f, 0.5f, 0.1f));
//    drawCube(shader, cubeVAO, model, glm::vec3(0.0f), glm::vec3(0.5f, 0.0f, 0.0f));
//}
//void drawTicketRoof(Shader& shader, unsigned int cubeVAO) {
//    glm::mat4 model = glm::mat4(1.0f); model = glm::translate(model, glm::vec3(-5.0f, 5.0f, 0.0f)); model = glm::scale(model, glm::vec3(20.0f, 0.2f, 15.0f));
//    drawCube(shader, cubeVAO, model, glm::vec3(0.9f));
//}
//void drawPlatformAndTracks(Shader& shader, unsigned int cubeVAO) {
//    glm::mat4 model;
//    model = glm::mat4(1.0f); model = glm::translate(model, glm::vec3(10.0f, 0.4f, 0.0f)); model = glm::scale(model, glm::vec3(8.0f, 0.8f, 20.0f));
//    drawCube(shader, cubeVAO, model, glm::vec3(0.6f, 0.6f, 0.65f));
//    // Yellow line
//    model = glm::mat4(1.0f); model = glm::translate(model, glm::vec3(6.2f, 0.81f, 0.0f)); model = glm::scale(model, glm::vec3(0.4f, 0.01f, 20.0f));
//    drawCube(shader, cubeVAO, model, glm::vec3(1.0f, 0.8f, 0.0f), glm::vec3(0.5f, 0.4f, 0.0f));
//    model = glm::mat4(1.0f); model = glm::translate(model, glm::vec3(18.0f, 0.05f, 0.0f)); model = glm::scale(model, glm::vec3(6.0f, 0.1f, 20.0f));
//    drawCube(shader, cubeVAO, model, glm::vec3(0.3f, 0.25f, 0.2f));
//    // Rails
//    model = glm::mat4(1.0f); model = glm::translate(model, glm::vec3(16.5f, 0.25f, 0.0f)); model = glm::scale(model, glm::vec3(0.2f, 0.2f, 20.0f));
//    drawCube(shader, cubeVAO, model, glm::vec3(0.2f));
//    model = glm::mat4(1.0f); model = glm::translate(model, glm::vec3(19.5f, 0.25f, 0.0f)); model = glm::scale(model, glm::vec3(0.2f, 0.2f, 20.0f));
//    drawCube(shader, cubeVAO, model, glm::vec3(0.2f));
//}
//void drawQueueRail(Shader& shader, unsigned int cubeVAO, glm::vec3 position) {
//    for (int i = 0; i < 4; i++) {
//        float z = i * 0.8f;
//        glm::mat4 model = glm::mat4(1.0f); model = glm::translate(model, position + glm::vec3(-0.8f, 0.5f, z)); model = glm::scale(model, glm::vec3(0.05f, 1.0f, 0.05f));
//        drawCube(shader, cubeVAO, model, glm::vec3(0.0f));
//        model = glm::mat4(1.0f); model = glm::translate(model, position + glm::vec3(0.8f, 0.5f, z)); model = glm::scale(model, glm::vec3(0.05f, 1.0f, 0.05f));
//        drawCube(shader, cubeVAO, model, glm::vec3(0.0f));
//        if (i < 3) {
//            model = glm::mat4(1.0f); model = glm::translate(model, position + glm::vec3(-0.8f, 0.8f, z + 0.4f)); model = glm::scale(model, glm::vec3(0.05f, 0.05f, 0.8f));
//            drawCube(shader, cubeVAO, model, glm::vec3(0.0f));
//            model = glm::mat4(1.0f); model = glm::translate(model, position + glm::vec3(0.8f, 0.8f, z + 0.4f)); model = glm::scale(model, glm::vec3(0.05f, 0.05f, 0.8f));
//            drawCube(shader, cubeVAO, model, glm::vec3(0.0f));
//        }
//    }
//}
//void drawBench(Shader& shader, unsigned int cubeVAO, glm::vec3 position) {
//    glm::mat4 model = glm::mat4(1.0f); model = glm::translate(model, position + glm::vec3(0.0f, 0.5f, 0.0f)); model = glm::scale(model, glm::vec3(1.5f, 0.1f, 3.0f));
//    drawCube(shader, cubeVAO, model, glm::vec3(0.6f, 0.4f, 0.2f));
//    for (int k = -1; k <= 1; k += 2) {
//        model = glm::mat4(1.0f); model = glm::translate(model, position + glm::vec3(0.0f, 0.25f, k * 1.0f)); model = glm::scale(model, glm::vec3(1.0f, 0.5f, 0.1f));
//        drawCube(shader, cubeVAO, model, glm::vec3(0.2f));
//    }
//}
//void drawPerson(Shader& shader, unsigned int cubeVAO, glm::vec3 position, glm::vec3 shirtColor) {
//    glm::mat4 model = glm::mat4(1.0f); model = glm::translate(model, position + glm::vec3(-0.15f, 0.4f, 0.0f)); model = glm::scale(model, glm::vec3(0.15f, 0.8f, 0.15f));
//    drawCube(shader, cubeVAO, model, glm::vec3(0.2f));
//    model = glm::mat4(1.0f); model = glm::translate(model, position + glm::vec3(0.15f, 0.4f, 0.0f)); model = glm::scale(model, glm::vec3(0.15f, 0.8f, 0.15f));
//    drawCube(shader, cubeVAO, model, glm::vec3(0.2f));
//    model = glm::mat4(1.0f); model = glm::translate(model, position + glm::vec3(0.0f, 1.1f, 0.0f)); model = glm::scale(model, glm::vec3(0.5f, 0.7f, 0.3f));
//    drawCube(shader, cubeVAO, model, shirtColor);
//    model = glm::mat4(1.0f); model = glm::translate(model, position + glm::vec3(0.0f, 1.6f, 0.0f)); model = glm::scale(model, glm::vec3(0.3f, 0.3f, 0.3f));
//    drawCube(shader, cubeVAO, model, glm::vec3(0.9f, 0.8f, 0.7f));
//}
//void drawCeilingFan(Shader& shader, unsigned int cubeVAO, glm::vec3 position) {
//    glm::mat4 model;
//    model = glm::mat4(1.0f); model = glm::translate(model, position + glm::vec3(0.0f, 0.25f, 0.0f)); model = glm::scale(model, glm::vec3(0.1f, 0.5f, 0.1f));
//    drawCube(shader, cubeVAO, model, glm::vec3(0.1f));
//    model = glm::mat4(1.0f); model = glm::translate(model, position);
//    // Custom Rotate Use
//    model = myRotate(model, glm::radians(fanAngle), glm::vec3(0.0f, 1.0f, 0.0f));
//    glm::mat4 hubModel = model;
//    model = glm::scale(model, glm::vec3(0.5f, 0.2f, 0.5f));
//    drawCube(shader, cubeVAO, model, glm::vec3(0.2f));
//    for (int i = 0; i < 4; i++) {
//        model = hubModel;
//        // Using custom rotate again
//        model = myRotate(model, glm::radians(i * 90.0f), glm::vec3(0.0f, 1.0f, 0.0f));
//        model = glm::translate(model, glm::vec3(1.0f, 0.0f, 0.0f)); model = glm::scale(model, glm::vec3(2.0f, 0.05f, 0.4f));
//        drawCube(shader, cubeVAO, model, glm::vec3(0.9f));
//    }
//}
//
//// --- INPUT PROCESSING ---
//void processInput(GLFWwindow* window) {
//    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) glfwSetWindowShouldClose(window, true);
//
//    // Movement (Simulator)
//    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) camera.MoveForward(deltaTime);
//    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) camera.MoveBackward(deltaTime);
//    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) camera.MoveLeft(deltaTime);
//    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) camera.MoveRight(deltaTime);
//    if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS) camera.MoveUp(deltaTime);
//    if (glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS) camera.MoveDown(deltaTime);
//
//    // Rotation (X, Y, Z)
//    if (glfwGetKey(window, GLFW_KEY_X) == GLFW_PRESS) camera.RotatePitch(30.0f * deltaTime);
//    if (glfwGetKey(window, GLFW_KEY_Y) == GLFW_PRESS) camera.RotateYaw(30.0f * deltaTime);
//    if (glfwGetKey(window, GLFW_KEY_Z) == GLFW_PRESS) camera.RotateRoll(30.0f * deltaTime);
//
//    // Rotate Around Point (Key F)
//    if (glfwGetKey(window, GLFW_KEY_F) == GLFW_PRESS) {
//        orbitAngle += 50.0f * deltaTime;
//        camera.OrbitAroundPoint(glm::vec3(0.0f, 2.0f, 0.0f), glm::radians(orbitAngle), 20.0f);
//    }
//
//    // Toggles
//    if (glfwGetKey(window, GLFW_KEY_1) == GLFW_PRESS && !keyProcessed[1]) { dirLightOn = !dirLightOn; keyProcessed[1] = true; std::cout << "Dir Light: " << dirLightOn << std::endl; }
//    if (glfwGetKey(window, GLFW_KEY_1) == GLFW_RELEASE) keyProcessed[1] = false;
//    if (glfwGetKey(window, GLFW_KEY_2) == GLFW_PRESS && !keyProcessed[2]) { pointLightOn = !pointLightOn; keyProcessed[2] = true; std::cout << "Point Light: " << pointLightOn << std::endl; }
//    if (glfwGetKey(window, GLFW_KEY_2) == GLFW_RELEASE) keyProcessed[2] = false;
//    if (glfwGetKey(window, GLFW_KEY_3) == GLFW_PRESS && !keyProcessed[3]) { spotLightOn = !spotLightOn; keyProcessed[3] = true; std::cout << "Spot Light: " << spotLightOn << std::endl; }
//    if (glfwGetKey(window, GLFW_KEY_3) == GLFW_RELEASE) keyProcessed[3] = false;
//    if (glfwGetKey(window, GLFW_KEY_5) == GLFW_PRESS && !keyProcessed[5]) { ambOn = !ambOn; keyProcessed[5] = true; std::cout << "Ambient: " << ambOn << std::endl; }
//    if (glfwGetKey(window, GLFW_KEY_5) == GLFW_RELEASE) keyProcessed[5] = false;
//    if (glfwGetKey(window, GLFW_KEY_6) == GLFW_PRESS && !keyProcessed[6]) { diffOn = !diffOn; keyProcessed[6] = true; std::cout << "Diffuse: " << diffOn << std::endl; }
//    if (glfwGetKey(window, GLFW_KEY_6) == GLFW_RELEASE) keyProcessed[6] = false;
//    if (glfwGetKey(window, GLFW_KEY_7) == GLFW_PRESS && !keyProcessed[7]) { specOn = !specOn; keyProcessed[7] = true; std::cout << "Specular: " << specOn << std::endl; }
//    if (glfwGetKey(window, GLFW_KEY_7) == GLFW_RELEASE) keyProcessed[7] = false;
//}
//
//void mouse_callback(GLFWwindow* window, double xpos, double ypos) {
//    if (firstMouse) { lastX = xpos; lastY = ypos; firstMouse = false; }
//    float xoffset = xpos - lastX; float yoffset = lastY - ypos; lastX = xpos; lastY = ypos;
//    camera.ProcessMouseMovement(xoffset, yoffset);
//}
//void framebuffer_size_callback(GLFWwindow* window, int width, int height) { glViewport(0, 0, width, height); }
//void scroll_callback(GLFWwindow* window, double xoffset, double yoffset) { camera.ProcessMouseScroll(static_cast<float>(yoffset)); }

#define GLM_ENABLE_EXPERIMENTAL
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <iostream>
#include <cmath>

#include "shader.h"
#include "camera.h"

// --- Global Variables ---
const unsigned int SCR_WIDTH = 1200;
const unsigned int SCR_HEIGHT = 800;

// Main Player Camera
Camera camera(glm::vec3(0.0f, 10.0f, 50.0f));

bool firstMouse = true;
float lastX = SCR_WIDTH / 2.0f;
float lastY = SCR_HEIGHT / 2.0f;

float deltaTime = 0.0f;
float lastFrame = 0.0f;
float fanAngle = 0.0f;
float orbitAngle = 0.0f;

// --- Lighting State Toggles ---
bool dirLightOn = true;
bool pointLightOn = true;
bool spotLightOn = true;
bool ambOn = true;
bool diffOn = true;
bool specOn = true;

bool keyProcessed[10] = { false };

// --- Function Prototypes ---
void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void mouse_callback(GLFWwindow* window, double xpos, double ypos);
void scroll_callback(GLFWwindow* window, double xoffset, double yoffset);
void processInput(GLFWwindow* window);
glm::mat4 myRotate(glm::mat4 model, float angle, glm::vec3 axis);

void drawCube(Shader& shader, unsigned int VAO, glm::mat4 model, glm::vec3 color, glm::vec3 emissive = glm::vec3(0.0f));
void drawWallWithDoor(Shader& shader, unsigned int VAO, glm::vec3 pos, glm::vec3 scale, float doorWidth, float doorHeight, float doorOffset, glm::vec3 color, bool isHorizontal);

// Scene Parts
void drawBuildingShell(Shader& shader, unsigned int VAO);
void drawInteriors(Shader& shader, unsigned int VAO);
void drawPlatform(Shader& shader, unsigned int VAO);
void drawEnvironment(Shader& shader, unsigned int VAO);
void drawFan(Shader& shader, unsigned int VAO, glm::vec3 position);
void drawPerson(Shader& shader, unsigned int VAO, glm::vec3 position, glm::vec3 shirtColor);

// Helper function to render the whole scene
void drawWholeScene(Shader& shader, unsigned int cubeVAO) {
    drawBuildingShell(shader, cubeVAO);
    drawInteriors(shader, cubeVAO);
    drawPlatform(shader, cubeVAO);
    drawEnvironment(shader, cubeVAO);
}

int main()
{
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "Railway Station - Split Screen", NULL, NULL);
    if (window == NULL) {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetScrollCallback(window, scroll_callback);
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }
    glEnable(GL_DEPTH_TEST);

    Shader ourShader("vertexShader.vs", "fragmentShader.fs");

    // Cube Data
    float cubeVertices[] = {
        // positions          // normals
        -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
         0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
         0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
         0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
        -0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
        -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,

        -0.5f, -0.5f,  0.5f,  0.0f,  0.0f, 1.0f,
         0.5f, -0.5f,  0.5f,  0.0f,  0.0f, 1.0f,
         0.5f,  0.5f,  0.5f,  0.0f,  0.0f, 1.0f,
         0.5f,  0.5f,  0.5f,  0.0f,  0.0f, 1.0f,
        -0.5f,  0.5f,  0.5f,  0.0f,  0.0f, 1.0f,
        -0.5f, -0.5f,  0.5f,  0.0f,  0.0f, 1.0f,

        -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,
        -0.5f,  0.5f, -0.5f, -1.0f,  0.0f,  0.0f,
        -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,
        -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,
        -0.5f, -0.5f,  0.5f, -1.0f,  0.0f,  0.0f,
        -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,

         0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,
         0.5f,  0.5f, -0.5f,  1.0f,  0.0f,  0.0f,
         0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,
         0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,
         0.5f, -0.5f,  0.5f,  1.0f,  0.0f,  0.0f,
         0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,

        -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,
         0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,
         0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,
         0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,
        -0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,
        -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,

        -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,
         0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,
         0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,
         0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,
        -0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,
        -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f
    };

    unsigned int cubeVAO, cubeVBO;
    glGenVertexArrays(1, &cubeVAO);
    glGenBuffers(1, &cubeVBO);
    glBindVertexArray(cubeVAO);
    glBindBuffer(GL_ARRAY_BUFFER, cubeVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(cubeVertices), cubeVertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    std::cout << "CONTROLS: W/A/S/D to move, Mouse to look, F to Orbit, 1-7 for Lights" << std::endl;

    while (!glfwWindowShouldClose(window))
    {
        float currentFrame = glfwGetTime();
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;
        fanAngle += 200.0f * deltaTime;

        processInput(window);

        glClearColor(0.5f, 0.7f, 0.9f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        ourShader.use();

        // --- Common Lighting Setup (Same for all viewports) ---
        ourShader.setBool("enableDirLight", dirLightOn);
        ourShader.setBool("enablePointLight", pointLightOn);
        ourShader.setBool("enableSpotLight", spotLightOn);
        ourShader.setBool("enableAmbient", ambOn);
        ourShader.setBool("enableDiffuse", diffOn);
        ourShader.setBool("enableSpec", specOn);

        ourShader.setVec3("lightDir", 0.0f, -1.0f, 0.0f);
        ourShader.setVec3("lightColor", 1.0f, 0.95f, 0.9f);
        ourShader.setVec3("pointLightPos[0]", -15.0f, 8.0f, -1.1f); // Ticket Room Bulb
        ourShader.setVec3("pointLightPos[1]", 15.0f, 8.0f, -1.1f);  // Waiting Room Bulb
        ourShader.setVec3("spotLightPos", camera.Position);
        ourShader.setVec3("spotLightDir", camera.Front);

        // Get Current Window Size
        int w, h;
        glfwGetFramebufferSize(window, &w, &h);

        // ==========================================
        // 1. TOP VIEW (Top Left Viewport)
        // ==========================================
        glViewport(0, h / 2, w / 2, h / 2); // x, y, width, height
        ourShader.setVec3("viewPos", glm::vec3(0.0f, 60.0f, 0.0f)); // Eye pos for lighting

        glm::mat4 projection = glm::perspective(glm::radians(45.0f), (float)(w / 2) / (float)(h / 2), 0.1f, 100.0f);
        glm::mat4 view = glm::lookAt(glm::vec3(0.0f, 60.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, -1.0f));

        ourShader.setMat4("projection", projection);
        ourShader.setMat4("view", view);
        drawWholeScene(ourShader, cubeVAO);

        // ==========================================
        // 2. FRONT VIEW (Top Right Viewport)
        // ==========================================
        glViewport(w / 2, h / 2, w / 2, h / 2);
        ourShader.setVec3("viewPos", glm::vec3(0.0f, 5.0f, 60.0f));

        view = glm::lookAt(glm::vec3(0.0f, 5.0f, 60.0f), glm::vec3(0.0f, 5.0f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f));

        ourShader.setMat4("projection", projection);
        ourShader.setMat4("view", view);
        drawWholeScene(ourShader, cubeVAO);

        // ==========================================
        // 3. MAIN PLAYER VIEW (Bottom Left Viewport)
        // ==========================================
        glViewport(0, 0, w / 2, h / 2);
        ourShader.setVec3("viewPos", camera.Position);

        projection = glm::perspective(glm::radians(camera.Zoom), (float)(w / 2) / (float)(h / 2), 0.1f, 100.0f);
        view = camera.GetViewMatrix();

        ourShader.setMat4("projection", projection);
        ourShader.setMat4("view", view);
        drawWholeScene(ourShader, cubeVAO);

        // ==========================================
        // 4. INSIDE VIEW (Bottom Right Viewport)
        // ==========================================
        glViewport(w / 2, 0, w / 2, h / 2);
        glm::vec3 insidePos = glm::vec3(20.0f, 5.0f, 10.0f); // Inside Waiting Room
        ourShader.setVec3("viewPos", insidePos);

        view = glm::lookAt(insidePos, glm::vec3(0.0f, 5.0f, 5.0f), glm::vec3(0.0f, 1.0f, 0.0f));

        ourShader.setMat4("projection", projection);
        ourShader.setMat4("view", view);
        drawWholeScene(ourShader, cubeVAO);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glDeleteVertexArrays(1, &cubeVAO);
    glDeleteBuffers(1, &cubeVBO);
    glfwTerminate();
    return 0;
}

// --- FUNCTIONS ---

glm::mat4 myRotate(glm::mat4 model, float angle, glm::vec3 axis) {
    return glm::rotate(model, angle, axis);
}

// --- Custom Rotate Function (My version of glm::rotate) ---
//glm::mat4 myRotate(glm::mat4 model, float angle, glm::vec3 axis) {
//    float c = cos(angle);
//    float s = sin(angle);
//    float t = 1.0f - c;
//    glm::vec3 a = glm::normalize(axis);
//    float x = a.x, y = a.y, z = a.z;
//    glm::mat4 rot = glm::mat4(1.0f);
//
//    // Rodrigues Rotation Matrix Construction
//    rot[0][0] = t * x * x + c;      rot[0][1] = t * x * y + s * z;    rot[0][2] = t * x * z - s * y;
//    rot[1][0] = t * x * y - s * z;    rot[1][1] = t * y * y + c;      rot[1][2] = t * y * z + s * x;
//    rot[2][0] = t * x * z + s * y;    rot[2][1] = t * y * z - s * x;    rot[2][2] = t * z * z + c;
//
//    return model * rot;
//}

void drawCube(Shader& shader, unsigned int VAO, glm::mat4 model, glm::vec3 color, glm::vec3 emissive) {
    shader.setMat4("model", model);
    shader.setVec3("objectColor", color);
    shader.setVec3("emissiveColor", emissive);
    glBindVertexArray(VAO);
    glDrawArrays(GL_TRIANGLES, 0, 36);
}

void drawWallWithDoor(Shader& shader, unsigned int VAO, glm::vec3 pos, glm::vec3 scale, float doorW, float doorH, float doorOffset, glm::vec3 color, bool isHorizontal) {
    glm::mat4 model;
    float wallThick = isHorizontal ? scale.z : scale.x;
    float totalW = isHorizontal ? scale.x : scale.z;
    float sideW = (totalW - doorW) / 2.0f;
    float headerH = scale.y - doorH;

    // Left Side
    float leftW = (totalW / 2) + doorOffset - (doorW / 2);
    if (leftW > 0.1f) {
        model = glm::mat4(1.0f);
        float shift = -(totalW / 2.0f) + (leftW / 2.0f);
        glm::vec3 localPos = isHorizontal ? glm::vec3(shift, 0.0f, 0.0f) : glm::vec3(0.0f, 0.0f, shift);
        model = glm::translate(model, pos + localPos);
        model = glm::scale(model, isHorizontal ? glm::vec3(leftW, scale.y, wallThick) : glm::vec3(wallThick, scale.y, leftW));
        drawCube(shader, VAO, model, color);
    }

    // Right Side
    float rightW = (totalW / 2) - doorOffset - (doorW / 2);
    if (rightW > 0.1f) {
        model = glm::mat4(1.0f);
        float shift = (totalW / 2.0f) - (rightW / 2.0f);
        glm::vec3 localPos = isHorizontal ? glm::vec3(shift, 0.0f, 0.0f) : glm::vec3(0.0f, 0.0f, shift);
        model = glm::translate(model, pos + localPos);
        model = glm::scale(model, isHorizontal ? glm::vec3(rightW, scale.y, wallThick) : glm::vec3(wallThick, scale.y, rightW));
        drawCube(shader, VAO, model, color);
    }

    // Header (Top)
    model = glm::mat4(1.0f);
    model = glm::translate(model, pos + glm::vec3(isHorizontal ? doorOffset : 0.0f, (scale.y / 2) - (headerH / 2), isHorizontal ? 0.0f : doorOffset));
    model = glm::scale(model, isHorizontal ? glm::vec3(doorW, headerH, wallThick) : glm::vec3(wallThick, headerH, doorW));
    drawCube(shader, VAO, model, color);
}

void drawBuildingShell(Shader& shader, unsigned int VAO) {
    glm::mat4 model;

    // --- BIG DIMENSIONS ---
    float height = 10.0f;
    float thick = 0.5f;

    // Ticket Room (Much Bigger)
    float tW = 30.0f; float tD = 20.0f;
    float tX = -15.0f; float tZ = 8.0f;

    // Waiting Room (Much Bigger)
    float wW = 35.0f; float wD = 20.0f;
    float wX = 17.5f;  float wZ = 8.0f;

    glm::vec3 wallColor = glm::vec3(0.85f, 0.85f, 0.80f);
    glm::vec3 roofColor = glm::vec3(0.6f, 0.2f, 0.1f);
    glm::vec3 floorColorTicket = glm::vec3(0.6f, 0.6f, 0.6f);
    glm::vec3 floorColorWaiting = glm::vec3(0.7f, 0.7f, 0.6f);
    glm::vec3 pillarColor = glm::vec3(0.4f, 0.2f, 0.1f);

    // --- FLOORS ---
    model = glm::translate(glm::mat4(1.0f), glm::vec3(tX, -thick / 2, tZ));
    model = glm::scale(model, glm::vec3(tW, thick, tD));
    drawCube(shader, VAO, model, floorColorTicket);

    model = glm::translate(glm::mat4(1.0f), glm::vec3(wX, -thick / 2, wZ));
    model = glm::scale(model, glm::vec3(wW, thick, wD));
    drawCube(shader, VAO, model, floorColorWaiting);

    // --- ROOFS ---
    model = glm::translate(glm::mat4(1.0f), glm::vec3(tX, height + thick / 2, tZ));
    model = glm::scale(model, glm::vec3(tW, thick, tD));
    drawCube(shader, VAO, model, roofColor);

    model = glm::translate(glm::mat4(1.0f), glm::vec3(wX, height + thick / 2, wZ));
    model = glm::scale(model, glm::vec3(wW, thick, wD));
    drawCube(shader, VAO, model, roofColor);

    // --- TICKET ROOM WALLS ---
    // Left Wall
    model = glm::translate(glm::mat4(1.0f), glm::vec3(tX - tW / 2 + thick / 2, height / 2, tZ));
    model = glm::scale(model, glm::vec3(thick, height, tD));
    drawCube(shader, VAO, model, wallColor);
    // Front Wall (Entry Door)
    drawWallWithDoor(shader, VAO, glm::vec3(tX, height / 2, tZ + tD / 2 - thick / 2), glm::vec3(tW, height, thick), 6.0f, 7.0f, 0.0f, wallColor, true);
    // Back Wall (Platform Door)
    drawWallWithDoor(shader, VAO, glm::vec3(tX, height / 2, tZ - tD / 2 + thick / 2), glm::vec3(tW, height, thick), 5.0f, 6.0f, 0.0f, wallColor, true);
    // Middle Dividing Wall
    drawWallWithDoor(shader, VAO, glm::vec3(0.0f, height / 2, tZ), glm::vec3(thick, height, tD), 4.0f, 6.0f, 0.0f, wallColor, false);

    // --- WAITING ROOM WALLS ---
    // Right Wall
    model = glm::translate(glm::mat4(1.0f), glm::vec3(wX + wW / 2 - thick / 2, height / 2, wZ));
    model = glm::scale(model, glm::vec3(thick, height, wD));
    drawCube(shader, VAO, model, wallColor);
    // Front Wall (Solid)
    model = glm::translate(glm::mat4(1.0f), glm::vec3(wX, height / 2, wZ + wD / 2 - thick / 2));
    model = glm::scale(model, glm::vec3(wW, height, thick));
    drawCube(shader, VAO, model, wallColor);
    // Back Wall
    drawWallWithDoor(shader, VAO, glm::vec3(wX, height / 2, wZ - wD / 2 + thick / 2), glm::vec3(wW, height, thick), 6.0f, 6.0f, 0.0f, wallColor, true);

    // --- VERANDA PILLARS ---
    float pillarZ = tZ + tD / 2 + 5.0f;

    // Left Pillar
    model = glm::translate(glm::mat4(1.0f), glm::vec3(tX - tW / 2 + 2.0f, height / 2.0f, pillarZ));
    model = glm::scale(model, glm::vec3(1.0f, height, 1.0f));
    drawCube(shader, VAO, model, pillarColor);

    // Right Pillar
    model = glm::translate(glm::mat4(1.0f), glm::vec3(tX + tW / 2 - 2.0f, height / 2.0f, pillarZ));
    model = glm::scale(model, glm::vec3(1.0f, height, 1.0f));
    drawCube(shader, VAO, model, pillarColor);

    // Veranda Roof
    model = glm::translate(glm::mat4(1.0f), glm::vec3(tX, height - 0.2f, (tZ + tD / 2 + pillarZ) / 2));
    model = glm::scale(model, glm::vec3(tW, 0.2f, 6.0f));
    drawCube(shader, VAO, model, glm::vec3(0.3f, 0.3f, 0.8f));
}

void drawInteriors(Shader& shader, unsigned int VAO) {
    glm::mat4 model;
    float tX = -15.0f;
    float wX = 17.5f;

    // --- TICKET ROOM INTERIOR ---
    // Large Counter
    model = glm::translate(glm::mat4(1.0f), glm::vec3(tX - 5.0f, 1.5f, 8.0f)); model = glm::scale(model, glm::vec3(4.0f, 1.5f, 10.0f));
    drawCube(shader, VAO, model, glm::vec3(0.6f, 0.3f, 0.1f));
    // Glass
    model = glm::translate(glm::mat4(1.0f), glm::vec3(tX - 2.9f, 3.5f, 8.0f)); model = glm::scale(model, glm::vec3(0.1f, 2.5f, 10.0f));
    drawCube(shader, VAO, model, glm::vec3(0.6f, 0.8f, 1.0f));
    // Fan
    drawFan(shader, VAO, glm::vec3(tX, 8.5f, 8.0f));
    // People
    for (int i = 0; i < 6; i++) {
        drawPerson(shader, VAO, glm::vec3(tX, 0.0f, 4.0f + i * 2.0f), glm::vec3(0.8f, 0.1f, 0.1f));
    }

    // --- WAITING ROOM INTERIOR ---
    // Food Shop
    model = glm::translate(glm::mat4(1.0f), glm::vec3(wX + 12.0f, 2.0f, 4.0f)); model = glm::scale(model, glm::vec3(8.0f, 4.0f, 5.0f));
    drawCube(shader, VAO, model, glm::vec3(0.9f, 0.5f, 0.0f));
    // Washroom
    model = glm::translate(glm::mat4(1.0f), glm::vec3(wX + 12.0f, 3.0f, 14.0f)); model = glm::scale(model, glm::vec3(6.0f, 6.0f, 5.0f));
    drawCube(shader, VAO, model, glm::vec3(0.7f, 0.8f, 0.9f));
    model = glm::translate(glm::mat4(1.0f), glm::vec3(17.0f, 2.0f, 13.0f)); model = glm::scale(model, glm::vec3(0.1f, 4.0f, 2.0f));
    drawCube(shader, VAO, model, glm::vec3(0.2f));

    // Benches
    for (int i = 0; i < 3; i++) {
        float z = 4.0f + i * 5.0f;
        float x = wX - 5.0f;
        model = glm::translate(glm::mat4(1.0f), glm::vec3(x, 0.8f, z)); model = glm::scale(model, glm::vec3(12.0f, 0.1f, 2.0f));
        drawCube(shader, VAO, model, glm::vec3(0.4f, 0.2f, 0.1f));
        drawCube(shader, VAO, glm::translate(glm::scale(glm::translate(glm::mat4(1.0f), glm::vec3(x - 4.0f, 0.4f, z)), glm::vec3(0.3f, 0.8f, 2.0f)), glm::vec3(1.0f)), glm::vec3(0.2f));
        drawCube(shader, VAO, glm::translate(glm::scale(glm::translate(glm::mat4(1.0f), glm::vec3(x + 4.0f, 0.4f, z)), glm::vec3(0.3f, 0.8f, 2.0f)), glm::vec3(1.0f)), glm::vec3(0.2f));
        drawPerson(shader, VAO, glm::vec3(x - 2.0f, 0.8f, z), glm::vec3(0.2f, 0.2f, 0.9f));
    }
    // Fan
    drawFan(shader, VAO, glm::vec3(wX, 8.5f, 8.0f));

    // --- LIGHT BULBS ---
    // Bulb 1: Ticket Room (Matching pointLightPos[0])
    model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(-15.0f, 8.0f, -1.1f)); // ????? -15, 8, 5
    model = glm::scale(model, glm::vec3(0.5f)); // ???? ??? ??? ???
    if (pointLightOn)
        drawCube(shader, VAO, model, glm::vec3(1.0f), glm::vec3(1.0f)); // ???? ?? ????? ?????? (????)
    else
        drawCube(shader, VAO, model, glm::vec3(0.3f), glm::vec3(0.0f)); // ?? ????? ???? ????? (????)

    // Bulb 2: Waiting Room (Matching pointLightPos[1])
    model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(15.0f, 8.0f, -1.1f)); // ????? 15, 8, 5
    model = glm::scale(model, glm::vec3(0.5f));
    if (pointLightOn)
        drawCube(shader, VAO, model, glm::vec3(1.0f), glm::vec3(1.0f));
    else
        drawCube(shader, VAO, model, glm::vec3(0.3f), glm::vec3(0.0f));
}

void drawPlatform(Shader& shader, unsigned int VAO) {
    float platZ = -8.0f;
    glm::mat4 model = glm::translate(glm::mat4(1.0f), glm::vec3(5.0f, -0.2f, platZ));
    model = glm::scale(model, glm::vec3(80.0f, 0.4f, 15.0f));
    drawCube(shader, VAO, model, glm::vec3(0.4f, 0.4f, 0.4f));
    model = glm::translate(glm::mat4(1.0f), glm::vec3(5.0f, 0.01f, -9.0f));
    model = glm::scale(model, glm::vec3(60.0f, 0.05f, 0.5f));
    drawCube(shader, VAO, model, glm::vec3(1.0f, 0.9f, 0.0f), glm::vec3(0.5f, 0.4f, 0.0f));
    float trackY = -1.2f; float trackZ = -20.0f;
    model = glm::translate(glm::mat4(1.0f), glm::vec3(5.0f, trackY, trackZ)); model = glm::scale(model, glm::vec3(120.0f, 0.2f, 8.0f));
    drawCube(shader, VAO, model, glm::vec3(0.3f, 0.2f, 0.1f));
    drawCube(shader, VAO, glm::translate(glm::scale(glm::translate(glm::mat4(1.0f), glm::vec3(5.0f, trackY + 0.2f, trackZ - 2.0f)), glm::vec3(120.0f, 0.2f, 0.2f)), glm::vec3(1.0f)), glm::vec3(0.2f));
    drawCube(shader, VAO, glm::translate(glm::scale(glm::translate(glm::mat4(1.0f), glm::vec3(5.0f, trackY + 0.2f, trackZ + 2.0f)), glm::vec3(120.0f, 0.2f, 0.2f)), glm::vec3(1.0f)), glm::vec3(0.2f));
    for (int i = -30; i < 30; i++) {
        model = glm::translate(glm::mat4(1.0f), glm::vec3(i * 2.0f, trackY + 0.1f, trackZ)); model = glm::scale(model, glm::vec3(0.5f, 0.1f, 5.0f));
        drawCube(shader, VAO, model, glm::vec3(0.4f, 0.3f, 0.2f));
    }
}

void drawEnvironment(Shader& shader, unsigned int VAO) {
    glm::mat4 model = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, -2.5f, 0.0f));
    model = glm::scale(model, glm::vec3(150.0f, 0.5f, 150.0f));
    drawCube(shader, VAO, model, glm::vec3(0.2f, 0.5f, 0.2f));
    model = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, -2.4f, 30.0f));
    model = glm::scale(model, glm::vec3(150.0f, 0.5f, 15.0f));
    drawCube(shader, VAO, model, glm::vec3(0.2f, 0.2f, 0.2f));
}

void drawFan(Shader& shader, unsigned int VAO, glm::vec3 position) {
    glm::mat4 model = glm::translate(glm::mat4(1.0f), position);
    model = myRotate(model, glm::radians(fanAngle), glm::vec3(0.0f, 1.0f, 0.0f));
    glm::mat4 center = model;
    model = glm::scale(model, glm::vec3(0.5f, 0.1f, 0.5f));
    drawCube(shader, VAO, model, glm::vec3(0.2f));
    for (int i = 0; i < 4; i++) {
        model = center;
        model = myRotate(model, glm::radians(i * 90.0f), glm::vec3(0.0f, 1.0f, 0.0f));
        model = glm::translate(model, glm::vec3(2.0f, 0.0f, 0.0f));
        model = glm::scale(model, glm::vec3(4.0f, 0.05f, 0.8f));
        drawCube(shader, VAO, model, glm::vec3(0.1f));
    }
}

void drawPerson(Shader& shader, unsigned int VAO, glm::vec3 position, glm::vec3 shirtColor) {
    glm::mat4 model;
    model = glm::translate(glm::mat4(1.0f), position + glm::vec3(-0.3f, 0.8f, 0.0f)); model = glm::scale(model, glm::vec3(0.25f, 1.6f, 0.25f));
    drawCube(shader, VAO, model, glm::vec3(0.1f));
    model = glm::translate(glm::mat4(1.0f), position + glm::vec3(0.3f, 0.8f, 0.0f)); model = glm::scale(model, glm::vec3(0.25f, 1.6f, 0.25f));
    drawCube(shader, VAO, model, glm::vec3(0.1f));
    model = glm::translate(glm::mat4(1.0f), position + glm::vec3(0.0f, 2.4f, 0.0f)); model = glm::scale(model, glm::vec3(0.9f, 1.6f, 0.5f));
    drawCube(shader, VAO, model, shirtColor);
    model = glm::translate(glm::mat4(1.0f), position + glm::vec3(0.0f, 3.5f, 0.0f)); model = glm::scale(model, glm::vec3(0.4f, 0.4f, 0.4f));
    drawCube(shader, VAO, model, glm::vec3(0.9f, 0.8f, 0.7f));
}

void processInput(GLFWwindow* window) {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) glfwSetWindowShouldClose(window, true);
    float speed = 20.0f * deltaTime;
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) camera.MoveForward(deltaTime * 2.5f);
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) camera.MoveBackward(deltaTime * 2.5f);
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) camera.MoveLeft(deltaTime * 2.5f);
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) camera.MoveRight(deltaTime * 2.5f);
    if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS) camera.MoveUp(deltaTime * 2.5f);
    if (glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS) camera.MoveDown(deltaTime * 2.5f);
    if (glfwGetKey(window, GLFW_KEY_X) == GLFW_PRESS) camera.RotatePitch(30.0f * deltaTime);
    if (glfwGetKey(window, GLFW_KEY_Y) == GLFW_PRESS) camera.RotateYaw(30.0f * deltaTime);
    if (glfwGetKey(window, GLFW_KEY_Z) == GLFW_PRESS) camera.RotateRoll(30.0f * deltaTime);
    if (glfwGetKey(window, GLFW_KEY_F) == GLFW_PRESS) {
        orbitAngle += 50.0f * deltaTime;
        camera.OrbitAroundPoint(glm::vec3(0.0f, 5.0f, 8.0f), glm::radians(orbitAngle), 50.0f);
    }
    if (glfwGetKey(window, GLFW_KEY_1) == GLFW_PRESS && !keyProcessed[1]) { dirLightOn = !dirLightOn; keyProcessed[1] = true; }
    if (glfwGetKey(window, GLFW_KEY_1) == GLFW_RELEASE) keyProcessed[1] = false;
    if (glfwGetKey(window, GLFW_KEY_2) == GLFW_PRESS && !keyProcessed[2]) { pointLightOn = !pointLightOn; keyProcessed[2] = true; }
    if (glfwGetKey(window, GLFW_KEY_2) == GLFW_RELEASE) keyProcessed[2] = false;
    if (glfwGetKey(window, GLFW_KEY_3) == GLFW_PRESS && !keyProcessed[3]) { spotLightOn = !spotLightOn; keyProcessed[3] = true; }
    if (glfwGetKey(window, GLFW_KEY_3) == GLFW_RELEASE) keyProcessed[3] = false;
    if (glfwGetKey(window, GLFW_KEY_5) == GLFW_PRESS && !keyProcessed[5]) { ambOn = !ambOn; keyProcessed[5] = true; }
    if (glfwGetKey(window, GLFW_KEY_5) == GLFW_RELEASE) keyProcessed[5] = false;
    if (glfwGetKey(window, GLFW_KEY_6) == GLFW_PRESS && !keyProcessed[6]) { diffOn = !diffOn; keyProcessed[6] = true; }
    if (glfwGetKey(window, GLFW_KEY_6) == GLFW_RELEASE) keyProcessed[6] = false;
    if (glfwGetKey(window, GLFW_KEY_7) == GLFW_PRESS && !keyProcessed[7]) { specOn = !specOn; keyProcessed[7] = true; }
    if (glfwGetKey(window, GLFW_KEY_7) == GLFW_RELEASE) keyProcessed[7] = false;
}

void mouse_callback(GLFWwindow* window, double xpos, double ypos) {
    if (firstMouse) { lastX = xpos; lastY = ypos; firstMouse = false; }
    float xoffset = xpos - lastX; float yoffset = lastY - ypos; lastX = xpos; lastY = ypos;
    camera.ProcessMouseMovement(xoffset, yoffset);
}
void framebuffer_size_callback(GLFWwindow* window, int width, int height) { glViewport(0, 0, width, height); }
void scroll_callback(GLFWwindow* window, double xoffset, double yoffset) { camera.ProcessMouseScroll(static_cast<float>(yoffset)); }