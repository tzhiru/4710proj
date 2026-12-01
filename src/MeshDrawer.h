#pragma  once

#ifndef LAB471_MESHDRAW_H_INCLUDED
#define LAB471_MESHDRAW_H_INCLUDED

#include "Shape.h"
#include "Program.h"
#include "MatrixStack.h"
#include "Mesh.h"
#include "Material.h"
#include "Texture.h"

#define PI 3.14159265358979323846

void drawCube(
	std::shared_ptr<MatrixStack> Model, 
	std::shared_ptr<Program> prog, 
	Mesh cube,
	glm::vec3 pos,
	int scaler,
	int t
	);

void drawTower(
	std::shared_ptr<MatrixStack> Model, 
	std::shared_ptr<Program> prog, 
	Mesh tower,
	glm::vec3 pos,
	int t
	);

void drawCommTower(
	std::shared_ptr<MatrixStack>, 
	std::shared_ptr<Program>,
	Mesh,
	float
	);
	
void drawTowers(
	std::shared_ptr<MatrixStack> Model, 
	std::shared_ptr<Program> prog, 
	Mesh tower
	);

void drawSign(
	std::shared_ptr<MatrixStack> Model, 
	std::shared_ptr<Program> prog, 
	Mesh sign
	);

void drawTree(std::shared_ptr<MatrixStack> Model, 
	std::shared_ptr<Program> prog, 
	Mesh trunk,
	Mesh leaf,
	bool shadow,
	std::shared_ptr<Texture> trunk_texture,
	std::shared_ptr<Texture> leaf_texture
	);

void drawTrees(std::shared_ptr<MatrixStack> Model, 
	std::shared_ptr<Program> prog, 
	Mesh trunk,
	Mesh leaf,
	bool shadow,
	std::shared_ptr<Texture> trunk_texture,
	std::shared_ptr<Texture> leaf_texture
	);

void SetModel(glm::vec3 trans, float rotY, float rotX, float sc, std::shared_ptr<Program> curS);

void setModel(std::shared_ptr<Program> prog, std::shared_ptr<MatrixStack>M);

#endif