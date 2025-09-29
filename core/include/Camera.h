#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/quaternion.hpp>

class Camera {
public: 
    Camera(float fieldOfVision, float aspectRatio, float nearClip, float farClip);   
    
    void setProjection(float fieldOfVision, float aspectRatio, float nearClip, float farClip);
    const glm::mat4& getProjectionMatrix() const { return _projectionMatrix; }
	const glm::mat4& getViewMatrix() const { return _viewMatrix; }
	const glm::mat4& getViewProjectionMatrix() const { return _viewProjectionMatrix; }
    
    const glm::vec3& getPosition() const { return _position; }
    void setPosition(const glm::vec3& position) { _position = position; calculateViewProjection(); }
    void setRotation(const glm::vec2& delta);
private:
    void calculateViewProjection();
    glm::quat getOrientation() const; 
    glm::mat4 _projectionMatrix;
	glm::mat4 _viewMatrix;
	glm::mat4 _viewProjectionMatrix;

    glm::vec3 _position = { 0.0f, 0.0f, 0.0f };
	float _pitch = 0.0f, _yaw = 0.0f;
    float _rotationSpeed = 0.1f;
};