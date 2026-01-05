#include "camera_system.h"

CameraSystem::CameraSystem(unsigned int shader, GLFWwindow* window) {
    this->window = window;

    glUseProgram(shader);
    viewLocation = glGetUniformLocation(shader, "view");
}

bool CameraSystem::update(
    std::unordered_map<unsigned int,TransformComponent> &transformComponents,
    unsigned int cameraID, CameraComponent& cameraComponent, float deltaTime) {

    glm::vec3& cameraPosition = transformComponents[cameraID].position;
    glm::vec3& cameraEulers = transformComponents[cameraID].eulers;
    float azimuthAngle = glm::radians(cameraEulers.z); // Yaw
    float elevationAngle = glm::radians(cameraEulers.y); // Pitch

    glm::vec3& right = cameraComponent.right;
    glm::vec3& up = cameraComponent.up;
    glm::vec3& forwards = cameraComponent.forwards;

    forwards = {
        glm::cos(azimuthAngle) * glm::cos(elevationAngle),
        glm::sin(azimuthAngle) * glm::cos(elevationAngle),
        glm::sin(elevationAngle)
    };
    right = glm::normalize(glm::cross(forwards, global_up));
    up = glm::normalize(glm::cross(right, forwards));

    glm::mat4 viewMatrix = glm::lookAt(cameraPosition, cameraPosition + forwards, up);

    glUniformMatrix4fv(viewLocation, 1, GL_FALSE, glm::value_ptr(viewMatrix));

    // Processamento do input do teclado (WASD para movimento)
    glm::vec3 positionDelta = {0.0f, 0.0f, 0.0f};
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
        positionDelta.x += 1.0f; // Mover para a frente
    }
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
        positionDelta.y -= 1.0f; // Mover para a esquerda
    }
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
        positionDelta.x -= 1.0f; // Mover para trás
    }
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
        positionDelta.y += 1.0f; // Mover para a direita
    }

    // Normaliza o vetor de movimento, para evitar velocidade diagonal maior...
    if (glm::length(positionDelta) > 0.1f) {
        positionDelta = glm::normalize(positionDelta);
        cameraPosition += 0.1f * positionDelta.x * forwards;
        cameraPosition += 0.1f * positionDelta.y * right;
    }

    // ESC para sair
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
        return true;
    }

    // mover rato para rodar a câmara
    glm::vec3 eulersDelta = {0.0f, 0.0f, 0.0f};
    double mouseX, mouseY;
    glfwGetCursorPos(window, &mouseX, &mouseY);
    glfwSetCursorPos(window, 320.0, 240.0);
    glfwPollEvents();

    eulersDelta.z = -0.1f * static_cast<float>(mouseX - 320.0);
    eulersDelta.y = -0.1f * static_cast<float>(mouseY - 240.0);

    cameraEulers.y = fminf(89.0f, fmaxf(-89.0f, cameraEulers.y + eulersDelta.y));

    cameraEulers.z += eulersDelta.z;
    if (cameraEulers.z > 360) {
        cameraEulers.z -= 360;
    }
    else if (cameraEulers.z < 0) {
        cameraEulers.z += 360;
    }

    return false;
}