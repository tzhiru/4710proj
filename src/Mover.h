#pragma  once

#ifndef LAB471_MOVER_H_INCLUDED
#define LAB471_MOVER_H_INCLUDED

#include <vector>
#include <cstdlib>
#include <iostream>

#include "Block.h"

/*
		 -Z ^

	A0	B1 	C2 	D3
	
	E4	F5 	G6	H7
 < -X   origin     +X >
	I8 	J9  K10 L11
	
	M12 N13	O14 P15

		 +Z v
*/

class Mover {
	
public:
	
	std::vector<Mesh> meshes; 
	std::vector<std::shared_ptr<Texture>> textures;
	
	void initField(void);
	void move(char axis, int dir);
	
	void Mover::draw(
		std::shared_ptr<MatrixStack> Model, 
		std::shared_ptr<Program> prog,
		float time,
		int progflag,
		int biome
	);
	
	void Mover::fieldInfo(void);
	
	std::vector<glm::vec3> Mover::getCollisionPoints(void);

private:

	bool field_init = false;
	
	std::vector<Block> field;
	std::vector<glm::vec3> coords;
	
	void shift(int loc, int now);
};

#endif