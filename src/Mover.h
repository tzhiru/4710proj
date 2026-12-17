#pragma  once

#ifndef LAB471_MOVER_H_INCLUDED
#define LAB471_MOVER_H_INCLUDED

#include <vector>
#include <cstdlib>
#include <iostream>

#include "Block.h"

class Mover {
	
public:
	
	std::vector<Mesh> meshes; 
	std::vector<std::shared_ptr<Texture>> textures;
	
	void initField(void);
	
	void move(char axis, int dir);
	
	void updateColls(void);
	
	void getColls(int block);
	
	void Mover::draw(
		std::shared_ptr<MatrixStack> Model, 
		std::shared_ptr<Program> prog,
		float time,
		int biome
	);
	
	std::vector<Block> field;
	std::vector<glm::vec3> collisions;

private:

	bool field_init = false;
	
	bool collflag = true;
	
	std::vector<glm::vec3> coords;
	
	void shift(int loc, int now);
};

#endif