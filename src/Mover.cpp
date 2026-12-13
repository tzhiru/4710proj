#include "Mover.h"

#define FLOOR -1.4f;

/*
		 -Z ^

	A0	B1 	C2 	D3
	
	E4	F5 	G6	H7
 < -X   origin     +X >
	I8 	J9  K10 L11
	
	M12 N13	O14 P15

		 +Z v
*/

void Mover::move(char axis, bool dir){
	if(axis == "z" && dir){
		for(int i = 0; i < 16; i++){
			if(i >= 12){
				field[i] = Block(coords[i], meshes, textures);
			}else{
				shift(i, i+4);
			}
		}
	}else if(axis == "z" && !dir){
		for(int i = 0; i < 16; i++){
			if(i <= 3){
				field[i] = Block(coords[i], meshes, textures);
			}else{
				shift(i+4, i);
			}
		}
	}else if(axis == "x" && -dir){
		for(int i = 0; i < 16; i++){
			if(i% 4 == 0){
				field[i] = Block(coords[i], meshes, textures);
			}else{
				shift(i, i+1);
			}
		}
	}else if(axis == "x" && dir){
		for(int i = 0; i < 16; i++){
			if(i == 3 || i == 7 || i == 11 || i == 15){
				field[i] = Block(coords[i], meshes, textures);
			}else{
				shift(i+1, i);
			}
		}
	}else{
		std::cout << "Invalid direction axis for Mover" << std::endl;
	}
}

void Mover::shift(int loc, int now){
	field[now].setPos(coords[loc]);
	field[loc] = field[now];
}

void Mover::initField(){
	if(!field_init){
		int unit = BLOCKSIZE/2;
		for (int x = -3; x <= 3; x += 2){
			for(int z = -3; z <= 3; z += 2){
				glm::vec3 pos = glm::vec3(unit*x, FLOOR, unit*z);
				field.push_back(Block(pos, meshes, textures));
				coords.push_back(pos);
			}
		}
		field_init = true;
	}
}