#include "Camera.h"

Camera::Camera(float fieldOfVision, float aspectRatio, float nearClip, float farClip): 
    _projectionMatrix(glm::perspective(glm::radians(fieldOfVision), aspectRatio, nearClip, farClip)), _viewMatrix(1.0f) {
    calculateViewProjection();
}

void Camera::setProjection(float fieldOfVision, float aspectRatio, float nearClip, float farClip) {
    _projectionMatrix = glm::perspective(glm::radians(fieldOfVision), aspectRatio, nearClip, farClip);
    calculateViewProjection();
}

glm::quat Camera::getOrientation() const {
	return glm::quat(glm::vec3(-_pitch, -_yaw, 0.0f));
}

void Camera::setRotation(const glm::vec2& delta) {
    glm::vec3 upDirection = glm::rotate(getOrientation(), glm::vec3(0.0f, 0.0f, 1.0f));
    float yawSign = upDirection.y < 0 ? -1.0f : 1.0f;
    _yaw += yawSign * delta.x * _rotationSpeed;
    _pitch += delta.y * _rotationSpeed;
    calculateViewProjection();
}

void Camera::calculateViewProjection() {
	glm::quat orientation = getOrientation();
	_viewMatrix = glm::translate(glm::mat4(1.0f), _position) * glm::toMat4(orientation);
	_viewMatrix = glm::inverse(_viewMatrix);
    _viewProjectionMatrix = _projectionMatrix * _viewMatrix;
}