#include "Camera.hpp"
#include "stb_image.h"

namespace gps {

    Camera::Camera(glm::vec3 position, glm::vec3 target, glm::vec3 up)
    {
        cameraPosition = position;
        cameraFrontDirection = glm::normalize(target);
        cameraUpDirection = glm::normalize(up);

        yaw = -90.0f;
        pitch = 0.0f;

        cameraRightDirection =
            glm::normalize(glm::cross(cameraFrontDirection, cameraUpDirection));
    }

    glm::mat4 Camera::getViewMatrix()
    {
        return glm::lookAt(
            cameraPosition,
            cameraPosition + cameraFrontDirection,
            cameraUpDirection
        );
    }

    void Camera::move(MOVE_DIRECTION direction, float speed)
    {
        if (direction == MOVE_FORWARD)
            cameraPosition += speed * cameraFrontDirection;

        if (direction == MOVE_BACKWARD)
            cameraPosition -= speed * cameraFrontDirection;

        if (direction == MOVE_RIGHT)
            cameraPosition += speed * cameraRightDirection;

        if (direction == MOVE_LEFT)
            cameraPosition -= speed * cameraRightDirection;
    }

    void Camera::rotate(float pitchOffset, float yawOffset)
    {
        pitch += pitchOffset;
        yaw   += yawOffset;

        if (pitch > 89.0f)
            pitch = 89.0f;
        if (pitch < -89.0f)
            pitch = -89.0f;

        glm::vec3 front;
        front.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
        front.y = sin(glm::radians(pitch));
        front.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));

        cameraFrontDirection = glm::normalize(front);

        cameraRightDirection = glm::normalize(
            glm::cross(cameraFrontDirection, glm::vec3(0.0f, 1.0f, 0.0f))
        );

        cameraUpDirection = glm::normalize(
            glm::cross(cameraRightDirection, cameraFrontDirection)
        );
    }
    glm::vec3 gps::Camera::getPosition() const {
        return cameraPosition;
    }
    void gps::Camera::setTopDownView()
    {
        cameraPosition = glm::vec3(0.0f, 25.0f, 0.0f);

        cameraFrontDirection = glm::vec3(0.0f, -1.0f, 0.0f);

        cameraUpDirection = glm::vec3(0.0f, 0.0f, -1.0f);

        cameraRightDirection = glm::normalize(
            glm::cross(cameraFrontDirection, cameraUpDirection)
        );

    }




}