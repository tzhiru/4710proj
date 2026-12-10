#pragma  once

#ifndef LAB471_CAMERA_H_INCLUDED
#define LAB471_CAMERA_H_INCLUDED

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <iostream>

// Mostly taken from Week 10 slides.

class Camera {

public: 

	glm::vec3 eye; // camera position
	float yaw;
	float pitch;
	float speed;
	float sens;
	
	Camera(glm::vec3 startPos) :
		eye(startPos), yaw(-90.0f), pitch(0.0f), speed(25.0f),
		sens(0.1f),
		center(glm::vec3(0.0f, 0.0f, -1.0f)),
		worldUp(glm::vec3(0.0f, 1.0f, 0.0f)) {
		updateCameraVectors();
	}
	
	glm::mat4 getViewMatrix() {
		return glm::lookAt(eye, eye + center, up);
	}
	
	void processKeyboard(char dir, float delta) {
		float vel = speed * delta;
		switch (dir) {
			case 'W':
				eye += center * vel;
			case 'S':
				eye -= center * vel;
			case 'A':
				eye -= right * vel;
			case 'D':
				eye += right * vel;
		}
		std::cout << "Eye position: " << eye.x << " " << eye.y << " "  << eye.z << " " << std::endl;
	}
	
	void processMouseMovement(float x_offset, float y_offset) {
		yaw += x_offset * sens;
		pitch += y_offset * sens;
		if(pitch > 79.5f){ pitch = 79.5f; }
		if(pitch < -79.5f){ pitch = -79.5f; }
		updateCameraVectors();
	}
	
private:
	
	glm::vec3 center; // "front" or target
	glm::vec3 up, right, worldUp;
	
	void updateCameraVectors() {
		glm::vec3 cam_dir;
		cam_dir.x = (cos(glm::radians(yaw)) * cos(glm::radians(pitch)));
		cam_dir.y = sin(glm::radians(pitch));
		cam_dir.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
		center = glm::normalize(cam_dir);
		right = glm::normalize(glm::cross(center, worldUp));
		up = glm::normalize(glm::cross(right, center));
	}
};

#endif