#include "Mover.h"

/*
		 -Z ^

	A0	B1 	C2 	D3
	
	E4	F5 	G6	H7
 < -X   origin     +X >
	I8 	J9  K10 L11
	
	M12 N13	O14 P15

		 +Z v
*/

void Mover::move(char axis, int dir){
	//std::cout << "Mover: " << axis << " " << dir << std::endl;
	if(axis == 'z' && dir){
		// new blocks: 12-15
		for(int i = 0; i < 16; i++){
			if(i >= 12){
				field[i] = Block(coords[i], rand() % 5, meshes, textures);
			}else{
				shift(i, i+4);
			}
		}
	}else if(axis == 'z'){
		// new blocks: 0-3
		for(int i = 15; i >= 0; i--){
			if(i <= 3){
				field[i] = Block(coords[i], rand() % 5, meshes, textures);
			}else{
				shift(i, i-4);
			}
		}
	}else if(axis == 'x' && dir){
		// 3, 7, 11, 15
		for(int i = 0; i < 16; i++){
			if(i % 4 == 3){
				field[i] = Block(coords[i], rand() % 5, meshes, textures);
			}else{
				shift(i, i+1);
			}
		}
	}else if(axis == 'x'){
		// 0, 4, 8, 12
		for(int i = 15; i >= 0; i--){
			if(i % 4 == 0){
				field[i] = Block(coords[i], rand() % 5, meshes, textures);
			}else{
				shift(i, i-1);
			}
		}
	}else{
		std::cout << "Invalid direction axis for Mover" << std::endl;
	}
	//fieldInfo();
}

void Mover::shift(int loc, int now){
	//std::cout << "Shifting: " << now << " into spot " << loc << std::endl;
	field[now].setPos(coords[loc]);
	field[loc] = field[now];
}

void Mover::draw(
	std::shared_ptr<MatrixStack> Model, 
	std::shared_ptr<Program> prog,
	float time,
	int progflag,
	int biome
){
	for(int i = 0; i < 16; i++){
		field[i].draw(Model, prog, time, progflag, biome);
	}
}

void Mover::initField(void){
	if(!field_init){
		int unit = BLOCKSIZE/2;
		for (int z = -3; z <= 3; z += 2){
			for(int x = -3; x <= 3; x += 2){
				glm::vec3 pos = glm::vec3((unit*x), -1.4f, (unit*z));
				field.push_back(Block(pos, rand() % 5, meshes, textures));
				coords.push_back(pos);
			}
		}
		field_init = true;
	}
}

void Mover::fieldInfo(void){
	for(int i = 0; i < 16; i++){
		//printf("i: %d // pos: (%f, %f) // seed: %d\n", i, (field[i].getPos()).x, (field[i].getPos()).z, field[i].getSeed());
		printf("i: %d // seed: %d\n", i, field[i].getSeed());
	}
}	