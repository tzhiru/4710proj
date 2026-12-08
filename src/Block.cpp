#include "Block.h"

#include "PoissonGenerator.h"
#define POISSON_PROGRESS_INDICATOR 1

// Always called 
void Block::draw(
	std::shared_ptr<MatrixStack> Model, 
	std::shared_ptr<Program> prog,
	int progflag,
	int z
){
	initPoisson(100, -1.0f);
	srand(seed);
	if(!setBiome){ // set biome indicator if not already (first draw)
		biome = z;
		setBiome = true;
	}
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
	if(biome <= 75){
		int road_rad = 5;
		for(int x = -BLOCKSIZE/2; x < BLOCKSIZE/2; x++){
			for(int z = -BLOCKSIZE/2; z < BLOCKSIZE/2; z++){
				
				if(randInt() > 50){
					glm::vec3 curr_pos = glm::vec3(pos.x + x, pos.y, pos.z + z);
					if((x < -3 || x >= 3) && (z < -3 || z >= 3) && (z % 2 == 0) && (x % 2 == 0)){
						//random suburb texture bind
						glm::vec3 scale = glm::vec3(randInt(1, 3), randInt(1, 100-biome), randInt(1, 3));
						drawCube(Model, prog, meshes[0], curr_pos, scale, temp);
					}
				}
			}
		}
	}else{
		initPoisson(100, 5.0f);
		for(int x = (pos.x - BLOCKSIZE/2); x < (pos.x + BLOCKSIZE/2); x++){
			for(int z = (pos.z - BLOCKSIZE/2); z < (pos.z + BLOCKSIZE/2); z++){
				
				if(randInt() <= biome-75){
					glm::vec3 tree_pos = glm::vec3(x + randFloat(2), 0.1f, z + randFloat(2));
					if(randInt() >= 20){	
						drawTree(Model, prog, tree_pos, meshes[1], meshes[2], textures[0], textures[1], false);
					}else{
						drawRock(Model, prog, meshes[3], textures[2], glm::vec3(tree_pos.x, -1.05f, tree_pos.z), (3.0 + randFloat()), randInt(0, 16), randInt(0, 31));
					}
				}
				
			}
		}
	}
}

void Block::drawUnTex(
	std::shared_ptr<MatrixStack> Model, 
	std::shared_ptr<Program> prog
){
	drawCube(Model, prog, meshes[0], pos, glm::vec3(1.0f * BLOCKSIZE, 0.5f, 1.0f * BLOCKSIZE), temp);
}

void Block::setPos(glm::vec3 newPos){
	pos = newPos;
}
	
glm::vec3 Block::getPos(){
	return pos;
}

void Block::initPoisson(int numPoints, float minDist){
	if(!poisson_init){
		PoissonGenerator::DefaultPRNG PRNG;
		const auto poisson_gen = PoissonGenerator::generatePoissonPoints( numPoints, PRNG, false, 30, minDist );
		for(int i = 0; i < numPoints; i++){
			poisson.push_back(glm::vec2(poisson_gen[i].x, poisson_gen[i].y));
			printf("%f %f\n", poisson[i].x, poisson[i].y);
		}
		poisson_init = true;
	}
}

float Block::randFloat(float divisor){
	return (((float)(rand()) / (float)(RAND_MAX)) * 2 - 1) / divisor;
}

int Block::randInt(int min, int max){
	return (rand() % (max - min + 1)) + min;
}
