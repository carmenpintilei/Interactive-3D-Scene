#include "Camera.hpp"
#include <glm/gtx/euler_angles.hpp>
#include <GLFW/glfw3.h>
namespace gps {

    //Camera constructor
    Camera::Camera(glm::vec3 cameraPosition, glm::vec3 cameraTarget, glm::vec3 cameraUp) {
        //TODO
        this->cameraPosition = cameraPosition;
        this->cameraTarget = cameraTarget;

        this->cameraFrontDirection = glm::normalize(cameraTarget - cameraPosition);
        this->originalFront = glm::vec3(0.0f, 0.0f, -1.0f);
        this->cameraRightDirection = glm::normalize(glm::cross(this->cameraFrontDirection, cameraUp));
        this->cameraUpDirection = -glm::cross(this->cameraFrontDirection, this->cameraRightDirection);
        this->worldUp = cameraUp;
    }

    //return the view matrix, using the glm::lookAt() function
    glm::mat4 Camera::getViewMatrix() {
        //TODO

        return glm::lookAt(this->cameraPosition, this->cameraTarget, this->cameraUpDirection);
    }

    //update the camera internal parameters following a camera move event
    void Camera::move(MOVE_DIRECTION direction, float speed) {
        //TODO
        switch (direction)
        {
        case gps::MOVE_FORWARD:
            this->cameraPosition = this->cameraPosition + speed * this->cameraFrontDirection;
            
            break;
        case gps::MOVE_BACKWARD:
            this->cameraPosition = this->cameraPosition - speed * this->cameraFrontDirection;
            
            break;
        case gps::MOVE_RIGHT:
            this->cameraPosition = this->cameraPosition + speed * this->cameraRightDirection;
            
            break;
        case gps::MOVE_LEFT:
            this->cameraPosition = this->cameraPosition - speed * this->cameraRightDirection;
            
            break;
        default:
            break;
        }

        this->cameraTarget = this->cameraPosition + this->cameraFrontDirection;
    }

    //update the camera internal parameters following a camera rotate event
    //yaw - camera rotation around the y axis
    //pitch - camera rotation around the x axis
    void Camera::rotate(float pitch, float yaw) {
        //TODO
        /*float localp = pitch;
        float localy = yaw;*/
        glm::mat4 m = glm::yawPitchRoll(glm::radians(yaw), glm::radians(pitch), glm::radians(0.0f));
        glm::vec4 cameraFrontVec4 = m * glm::vec4(this->originalFront, 0.0f);
        this->cameraFrontDirection = glm::vec3(cameraFrontVec4.x, cameraFrontVec4.y, cameraFrontVec4.z);

        this->cameraRightDirection = glm::normalize(glm::cross(this->cameraFrontDirection, this->worldUp));
        this->cameraUpDirection = -glm::cross(this->cameraFrontDirection, this->cameraRightDirection);
        this->cameraTarget = this->cameraPosition + this->cameraFrontDirection;
    }
    void Camera::mouseCallback(GLFWwindow* window, double xPos, double yPos)
    {
        if (firstMouse) {
            lastX = static_cast<float>(xPos);
            lastY = static_cast<float>(yPos);
            firstMouse = false;
        }
        float xOffset = static_cast<float>(xPos) - lastX;
        float yOffset = lastY - static_cast<float>(yPos);
        lastX = static_cast<float>(xPos);
        lastY = static_cast<float>(yPos);
        xOffset *= sensivity;
        yOffset *= sensivity;
        yaw += xOffset;
        pitch += yOffset;
        if (pitch > 89.0f)
            pitch = 89.0f;
        if (pitch < -89.0f)
            pitch = -89.0f;
        rotate(pitch, yaw);
    }

}