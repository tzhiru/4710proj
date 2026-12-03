#include "Block.h"

void Block::draw(
	std::shared_ptr<MatrixStack> Model, 
	std::shared_ptr<Program> prog,
	int progflag,
	int z
){
	srand(seed);
	biome = z;
	if(progflag == 1){ // No texture
		drawUnTex(Model, prog);
	}else if(progflag == 2){ // Textured
		drawTex(Model, prog);
	}
}

void Block::drawTex(
	std::shared_ptr<MatrixStack> Model, 
	std::shared_ptr<Program> prog
){
	for(int x = (pos.x - BLOCKSIZE/2); x < (pos.x + BLOCKSIZE/2); x++){
		for(int z = (pos.z - BLOCKSIZE/2); z < (pos.z + BLOCKSIZE/2); z++){
			
			if(randInt() <= biome){
				glm::vec3 tree_pos = glm::vec3(x + randFloat(2), 0.1f, z + randFloat(2));
				drawTree(Model, prog, tree_pos, meshes[1], meshes[2], textures[0], textures[1], false);
			}
		}
	}
}

void Block::drawUnTex(
	std::shared_ptr<MatrixStack> Model, 
	std::shared_ptr<Program> prog
){
	drawCube(Model, prog, meshes[0], pos, BLOCKSIZE, temp);
}

void Block::setPos(glm::vec3 newPos){
	pos = newPos;
}
	
glm::vec3 Block::getPos(){
	return pos;
}

float Block::randFloat(float divisor){
	return (((float)(rand()) / (float)(RAND_MAX)) * 2 - 1) / divisor;
}

int Block::randInt(int min, int max){
	return (rand() % (max - min + 1)) + min;
}
