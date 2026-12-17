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

void drawSunflower(
	std::shared_ptr<MatrixStack> Model, 
	std::shared_ptr<Program> prog, 
	glm::vec3 pos,
	Mesh stem,
	Mesh petal,
	std::shared_ptr<Texture> stem_tex,
	std::shared_ptr<Texture> petal_tex
	);

void drawRock(
	std::shared_ptr<MatrixStack> Model, 
	std::shared_ptr<Program> prog, 
	Mesh rock,
	std::shared_ptr<Texture> texture,
	glm::vec3 pos,
	float scaler,
	int rot,
	int index
	);

void drawTurbine(
	std::shared_ptr<MatrixStack> Model, 
	std::shared_ptr<Program> prog, 
	Mesh mesh,
	glm::vec3 pos,
	float time
	);
	
void drawCube(
	std::shared_ptr<MatrixStack> Model, 
	std::shared_ptr<Program> prog, 
	Mesh cube,
	glm::vec3 pos,
	glm::vec3 scaler,
	int t
	);

void drawSign(
	std::shared_ptr<MatrixStack> Model, 
	std::shared_ptr<Program> prog, 
	Mesh sign
	);

void drawTree(std::shared_ptr<MatrixStack> Model, 
	std::shared_ptr<Program> prog, 
	glm::vec3 position,
	Mesh trunk,
	Mesh leaf,
	std::shared_ptr<Texture> trunk_texture,
	std::shared_ptr<Texture> leaf_texture,
	bool shadow
	);

void SetModel(glm::vec3 trans, float rotY, float rotX, float sc, std::shared_ptr<Program> curS);

void setModel(std::shared_ptr<Program> prog, std::shared_ptr<MatrixStack>M);

#endif