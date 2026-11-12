#pragma  once

#ifndef LAB471_DRAWMESH_H_INCLUDED
#define LAB471_DRAWMESH_H_INCLUDED

#include "Shape.h"
#include "Program.h"
#include "MatrixStack.h"
#include "Mesh.h"
#include "Material.h"

#define PI 3.14159265358979323846

void drawBunnies(
	std::shared_ptr<MatrixStack>,
	std::shared_ptr<Program>,
	std::shared_ptr<Shape>, 
	bool shadow
	);

void drawCommTower(
	std::shared_ptr<MatrixStack>, 
	std::shared_ptr<Program>,
	std::vector<std::shared_ptr<Shape>>,
	glm::vec3,
	glm::vec3,
	float
	);

void drawTower(
	std::shared_ptr<MatrixStack>, 
	std::shared_ptr<Program>,
	std::vector<std::shared_ptr<Shape>>,
	glm::vec3,
	glm::vec3
	);

void drawSign(
	std::shared_ptr<MatrixStack>, 
	std::shared_ptr<Program>,
	std::vector<std::shared_ptr<Shape>>,
	glm::vec3,
	glm::vec3
	);

void drawTrees(
	std::shared_ptr<MatrixStack>, 
	std::shared_ptr<Program>, 
	std::vector<std::shared_ptr<Shape>>,
	bool shadow,
	glm::vec3,
	glm::vec3
	);
	
void SetModel(glm::vec3 trans, float rotY, float rotX, float sc, std::shared_ptr<Program> curS);

void setModel(std::shared_ptr<Program> prog, std::shared_ptr<MatrixStack>M);


#endif