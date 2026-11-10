#pragma  once

#ifndef LAB471_MESH_H_INCLUDED
#define LAB471_MESH_H_INCLUDED


#include "Shape.h"
#include "Program.h"

#include <iostream>

#define MIN(a, b) ((a) < (b) ? (a) : (b)) 
#define MAX(a, b) ((a) > (b) ? (a) : (b)) 


void meshLoader(
	const std::string& resourceDirectory, 
	std::vector<std::shared_ptr<Shape>>& mesh, 
	std::string mFile, 
	glm::vec3& mMin, 
	glm::vec3& mMax
);

glm::vec3 findCenter(glm::vec3 min, glm::vec3 max);

float maxExtent(glm::vec3 min, glm::vec3 max);

#endif