#pragma  once

#ifndef LAB471_MOVER_H_INCLUDED
#define LAB471_MOVER_H_INCLUDED

#include "Block.h"
#include <vector>

/*
		 -Z ^

	A1	B2 	C3 	D4
	
	E5	F6 	G7	H8
 < -X   origin     +X >
	I9 	J10 K11 L12
	
	M13 N14	O15 P16

		 +Z v
*/

class Mover {
	
public:
	
	std::vector<Mesh> meshes; 
	std::vector<std::shared_ptr<Texture>> textures;
	
	void initField();
	void move(char axis, bool dir);

private:

	bool field_init = false;
	
	std::vector<Block> field;
	std::vector<glm::vec3> coords;
}

#endif