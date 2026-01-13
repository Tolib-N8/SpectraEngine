#include "Camera.h"

namespace Spectra {

    Camera::Camera() {
        UpdateViewMatrix();
        UpdateProjectionMatrix();
    }

    void Camera::SetPosition(const glm::vec3& position) {
        m_Position = position;
        m_ViewDirty = true;
    }

    void Camera::SetRotation(const glm::vec3& rotation) {
        m_Rotation = rotation;
        m_ViewDirty = true;
    }

    void Camera::SetPerspective(float fov, float aspect, float zNear, float zFar) {
        m_Fov = fov;
        m_AspectRatio = aspect;
        m_NearClip = zNear;
        m_FarClip = zFar;
        m_ProjectionDirty = true;
    }

    const glm::mat4& Camera::GetViewMatrix() {
        if (m_ViewDirty) {
            UpdateViewMatrix();
        }
        return m_ViewMatrix;
    }

    const glm::mat4& Camera::GetProjectionMatrix() {
        if (m_ProjectionDirty) {
            UpdateProjectionMatrix();
        }
        return m_ProjectionMatrix;
    }

    void Camera::UpdateViewMatrix() {
        glm::mat4 transform = glm::translate(glm::mat4(1.0f), m_Position);
        
        // Rotate: Z first (roll), then Y (yaw), then X (pitch)
        // Actually for a camera look, we usually just want simple FPS rotations or LookAt.
        // Let's implement full Euler rotation:
        transform = glm::rotate(transform, glm::radians(m_Rotation.z), glm::vec3(0.0f, 0.0f, 1.0f));
        transform = glm::rotate(transform, glm::radians(m_Rotation.y), glm::vec3(0.0f, 1.0f, 0.0f));
        transform = glm::rotate(transform, glm::radians(m_Rotation.x), glm::vec3(1.0f, 0.0f, 0.0f));
        
        // View matrix is the inverse of the camera transform
        m_ViewMatrix = glm::inverse(transform);
        m_ViewDirty = false;
    }

    void Camera::UpdateProjectionMatrix() {
        m_ProjectionMatrix = glm::perspective(glm::radians(m_Fov), m_AspectRatio, m_NearClip, m_FarClip);
        m_ProjectionMatrix[1][1] *= -1; // Vulkan Y-flip
        m_ProjectionDirty = false;
    }
    
    glm::vec3 Camera::GetForward() const {
        // Extract forward vector from rotation or view matrix
        // Default forward is -Z in OpenGL/Vulkan convention usually if using Right Handed.
        // Let's calculate from rotation angles for accuracy
        glm::vec3 forward;
        forward.x = cos(glm::radians(m_Rotation.y)) * cos(glm::radians(m_Rotation.x));
        forward.y = sin(glm::radians(m_Rotation.x));
        forward.z = sin(glm::radians(m_Rotation.y)) * cos(glm::radians(m_Rotation.x));
        return glm::normalize(forward); 
        // Note: verify coordinate system later. Standard is usually different.
        // Simple View Matrix approach might be easier:
        // Inverse of View Matrix (Camera Transform) -> 3rd column is Back, -3rd is Forward.
    }

    glm::vec3 Camera::GetRight() const {
        return glm::cross(GetForward(), glm::vec3(0.0f, 1.0f, 0.0f));
    }

    glm::vec3 Camera::GetUp() const {
        return glm::cross(GetRight(), GetForward());
    }

}
