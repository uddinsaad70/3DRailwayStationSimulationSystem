#ifndef CAMERA_H
#define CAMERA_H

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

// ?????? ??????
const float YAW = -90.0f;
const float PITCH = 0.0f;
const float ROLL = 0.0f;
const float SPEED = 5.5f; // ????? ???? ?????? ???
const float SENSITIVITY = 0.1f;
const float ZOOM = 45.0f;

class Camera {
public:
    glm::vec3 Position;
    glm::vec3 Front;
    glm::vec3 Up;
    glm::vec3 Right;
    glm::vec3 WorldUp;

    // Euler Angles
    float Yaw;
    float Pitch;
    float Roll; // Roll ??? ??? ?????

    float MovementSpeed;
    float MouseSensitivity;
    float Zoom;

    // ????????????
    Camera(glm::vec3 position = glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f), float yaw = YAW, float pitch = PITCH)
        : Front(glm::vec3(0.0f, 0.0f, -1.0f)), MovementSpeed(SPEED), MouseSensitivity(SENSITIVITY), Zoom(ZOOM), Roll(ROLL)
    {
        Position = position;
        WorldUp = up;
        Yaw = yaw;
        Pitch = pitch;
        updateCameraVectors();
    }

    // ??? ??????????? (Roll ????????? ???? ???? ???? ???????? ????? ??? ????, ??? ????? ???-?? ??? ???)
    glm::mat4 GetViewMatrix()
    {
        // Roll ????????? ???? ???? ???? Up ???????? ????? ???
        glm::mat4 roll_mat = glm::rotate(glm::mat4(1.0f), glm::radians(Roll), Front);
        glm::vec3 newUp = glm::vec3(roll_mat * glm::vec4(Up, 0.0f));

        return glm::lookAt(Position, Position + Front, newUp);
    }

    // --- Movement Functions (W, S, A, D, E, R) ---
    void MoveForward(float deltaTime) {
        Position += Front * MovementSpeed * deltaTime;
    }
    void MoveBackward(float deltaTime) {
        Position -= Front * MovementSpeed * deltaTime;
    }
    void MoveLeft(float deltaTime) {
        Position -= Right * MovementSpeed * deltaTime;
    }
    void MoveRight(float deltaTime) {
        Position += Right * MovementSpeed * deltaTime;
    }
    void MoveUp(float deltaTime) {
        Position += WorldUp * MovementSpeed * deltaTime; // Key E
    }
    void MoveDown(float deltaTime) {
        Position -= WorldUp * MovementSpeed * deltaTime; // Key R
    }

    // --- Rotation Functions (X, Y, Z) ---
    void RotatePitch(float angle) {
        Pitch += angle;
        // ???????????? (???? ????? ?? ???)
        if (Pitch > 89.0f) Pitch = 89.0f;
        if (Pitch < -89.0f) Pitch = -89.0f;
        updateCameraVectors();
    }
    void RotateYaw(float angle) {
        Yaw += angle;
        updateCameraVectors();
    }
    void RotateRoll(float angle) {
        Roll += angle;
        // Roll ?? ???? ?????? ????? ???? ???? ???? ????, ??? ?????? ??? ???????????? ????????? ??? ???
    }

    // --- Special: Rotate Around a Look-At Point (Key F) ---
    void OrbitAroundPoint(glm::vec3 point, float angle, float radius) {
        float camX = sin(angle) * radius;
        float camZ = cos(angle) * radius;

        Position = glm::vec3(point.x + camX, Position.y, point.z + camZ);

        // ?? ??? ???????? ???? ?????? ?????
        Front = glm::normalize(point - Position);
        Right = glm::normalize(glm::cross(Front, WorldUp));
        Up = glm::normalize(glm::cross(Right, Front));
    }

    // ???? ??? ??? ???? ????
    void ProcessMouseMovement(float xoffset, float yoffset, GLboolean constrainPitch = true)
    {
        xoffset *= MouseSensitivity;
        yoffset *= MouseSensitivity;
        Yaw += xoffset;
        Pitch += yoffset;
        if (constrainPitch) {
            if (Pitch > 89.0f) Pitch = 89.0f;
            if (Pitch < -89.0f) Pitch = -89.0f;
        }
        updateCameraVectors();
    }

    void ProcessMouseScroll(float yoffset)
    {
        Zoom -= (float)yoffset;
        if (Zoom < 1.0f) Zoom = 1.0f;
        if (Zoom > 45.0f) Zoom = 45.0f;
    }

private:
    void updateCameraVectors()
    {
        glm::vec3 front;
        front.x = cos(glm::radians(Yaw)) * cos(glm::radians(Pitch));
        front.y = sin(glm::radians(Pitch));
        front.z = sin(glm::radians(Yaw)) * cos(glm::radians(Pitch));
        Front = glm::normalize(front);
        Right = glm::normalize(glm::cross(Front, WorldUp));
        Up = glm::normalize(glm::cross(Right, Front));
    }
};
#endif