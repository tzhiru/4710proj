#include "Block.h"

void Block::draw(
	std::shared_ptr<MatrixStack> Model, 
	std::shared_ptr<Program> prog, 
	Mesh mesh
){
	drawCube(Model, prog, mesh, pos, BLOCKSIZE, temp);
}

void Block::setPos(glm::vec3 newPos){
	pos = newPos;
}
	
glm::vec3 Block::getPos(){
	return pos;
}
