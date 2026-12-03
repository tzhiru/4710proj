#pragma  once

#ifndef LAB471_BLOCK_H_INCLUDED
#define LAB471_BLOCK_H_INCLUDED

#include "Mesh.h"
#include "MeshDrawer.h"
#include "Shape.h"
#include "Program.h"
#include "Texture.h"

#include <cstdlib>
#include <ctime>
#include <iostream>

#define BLOCKSIZE 10

class Block {
	
public: 

	Block(
	glm::vec3 coords, 
	int t
	){
		pos = coords;
		temp = t;
	};
	
	Block(
	glm::vec3 coords, 
	int t, 
	std::vector<Mesh> mesh,
	std::vector<std::shared_ptr<Texture>> tex
	){
		pos = coords;
		temp = t;
		meshes = mesh;
		textures = tex;
	};
	
	void setPos(glm::vec3 newPos);
	glm::vec3 getPos();

	void draw(
		std::shared_ptr<MatrixStack> Model, 
		std::shared_ptr<Program> prog,
		int progflag,
		int z
	);
	
	std::vector<Mesh> meshes; 
	std::vector<std::shared_ptr<Texture>> textures;

private:

	int seed = rand();
	int temp;
	glm::vec3 pos = glm::vec3(0);
	int biome = 0;
	bool setBiome = false;
	
	void drawUnTex(
		std::shared_ptr<MatrixStack> Model, 
		std::shared_ptr<Program> prog
	);

	void drawTex(
		std::shared_ptr<MatrixStack> Model, 
		std::shared_ptr<Program> prog
	);
	
	
	float randFloat(float divisor = 1.0f);
	int randInt(int min = 0, int max = 100);
};

#endif