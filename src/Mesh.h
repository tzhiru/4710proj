#pragma  once

#ifndef LAB471_MESH_H_INCLUDED
#define LAB471_MESH_H_INCLUDED


#include "Shape.h"
#include "Program.h"

#include <iostream>

#define MIN(a, b) ((a) < (b) ? (a) : (b)) 
#define MAX(a, b) ((a) > (b) ? (a) : (b)) 

class Mesh {
	
public: 

	std::vector<std::shared_ptr<Shape>> mesh;
	
	void load(const std::string& resourceDirectory, std::string mFile);
	
	float get_scale();
	
	glm::vec3 get_center();
	
	void draw_all(std::shared_ptr<Program> prog);
	
	glm::vec3 Mesh::subset_center(int min, int max);

private:
	
	glm::vec3 find_center(glm::vec3 min, glm::vec3 max);
	
	float max_extent(glm::vec3 min, glm::vec3 max);
	
	glm::vec3 center = glm::vec3(0);
	
	float extent = 0.0f;
};

#endif