#pragma  once

#ifndef LAB471_BLOCK_H_INCLUDED
#define LAB471_BLOCK_H_INCLUDED

#include "Mesh.h"
#include "MeshDrawer.h"
#include "Shape.h"
#include "Program.h"

#include <cstdlib>
#define BLOCKSIZE 20

class Block {
	
public: 

	glm::vec3 pos = glm::vec3(0);
	int temp;
	
	Block(glm::vec3 coords, int t){
		pos = coords;
		temp = t;
	};
	
	void setPos(glm::vec3 newPos);
	glm::vec3 getPos();
	
	void draw(
		std::shared_ptr<MatrixStack> Model, 
		std::shared_ptr<Program> prog, 
		Mesh mesh
	);

};

#endif