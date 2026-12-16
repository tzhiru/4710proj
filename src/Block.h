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

#define MIN(a, b) ((a) < (b) ? (a) : (b)) 
#define MAX(a, b) ((a) > (b) ? (a) : (b)) 

class Block {
	
public: 
	
	Block(
	glm::vec3 coords, 
	std::vector<Mesh> mesh,
	std::vector<std::shared_ptr<Texture>> tex
	){
		pos = coords;
		meshes = mesh;
		textures = tex;
	};
	
	void setPos(glm::vec3 newPos){
		coll.clear();
		pos = newPos;
	}
		
	glm::vec3 getPos(void){
		return pos;
	}
	
	int getSeed(void){
		return seed;
	}
	
	void draw(
		std::shared_ptr<MatrixStack> Model, 
		std::shared_ptr<Program> prog,
		float time,
		int progflag,
		int b
	);
	
	std::vector<Mesh> meshes; 
	std::vector<std::shared_ptr<Texture>> textures;
	
	std::vector<glm::vec3> coll;

private:

	int seed = rand();
	
	glm::vec3 pos = glm::vec3(0);
	
	int biome = 0;
	
	bool setBiome = false;
	
	std::vector<glm::vec2> poisson;
	
	bool setPoisson = false;
	
	bool first = true;
	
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