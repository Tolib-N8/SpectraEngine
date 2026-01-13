#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

namespace Spectra {

    class Camera {
    public:
        Camera();

        void SetPosition(const glm::vec3& position);
        void SetRotation(const glm::vec3& rotation); // Euler angles (degrees)
        
        void SetPerspective(float fov, float aspect, float zNear, float zFar);
        
        const glm::mat4& GetViewMatrix();
        const glm::mat4& GetProjectionMatrix();
        
        const glm::vec3& GetPosition() const { return m_Position; }
        const glm::vec3& GetRotation() const { return m_Rotation; }
        
        glm::vec3 GetForward() const;
        glm::vec3 GetRight() const;
        glm::vec3 GetUp() const;

    private:
        void UpdateViewMatrix();
        void UpdateProjectionMatrix();

    private:
        glm::vec3 m_Position{0.0f, 0.0f, 0.0f};
        glm::vec3 m_Rotation{0.0f, 0.0f, 0.0f}; // Pitch, Yaw, Roll

        float m_Fov = 45.0f;
        float m_AspectRatio = 1.0f;
        float m_NearClip = 0.1f;
        float m_FarClip = 1000.0f;

        glm::mat4 m_ViewMatrix{1.0f};
        glm::mat4 m_ProjectionMatrix{1.0f};
        
        bool m_ViewDirty = true;
        bool m_ProjectionDirty = true;
    };

}
