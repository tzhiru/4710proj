#pragma  once

#ifndef LAB471_BLOCK_H_INCLUDED
#define LAB471_BLOCK_H_INCLUDED

#include <cstdlib>
#include <ctime>
#include <iostream>
#include <vector>

#include "Mesh.h"
#include "MeshDrawer.h"
#include "Shape.h"
#include "Program.h"
#include "Texture.h"
#include "resource_codes.h"

#define BLOCKSIZE 26
#define BIOMEMAX 100

#define MIN(a, b) ((a) < (b) ? (a) : (b)) 
#define MAX(a, b) ((a) > (b) ? (a) : (b)) 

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
	
	void Block::setPos(glm::vec3 newPos){
		pos = newPos;
	}
		
	glm::vec3 Block::getPos(){
		return pos;
	}
		
	void draw(
		std::shared_ptr<MatrixStack> Model, 
		std::shared_ptr<Program> prog,
		float time,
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
	
	std::vector<glm::vec2> poisson;
	bool setPoisson = false;
	
	void drawUnTex(
		std::shared_ptr<MatrixStack> Model, 
		std::shared_ptr<Program> prog
	);

	void drawTex(
		std::shared_ptr<MatrixStack> Model, 
		std::shared_ptr<Program> prog,
		float time
	);

	void initPoisson(int numPoints, float minDist);
	
	float randFloat(float divisor = 1.0f);
	int randInt(int min = 0, int max = 100);
};

#endif