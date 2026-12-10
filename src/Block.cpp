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
	//if(biome > 40){
	if(true){
		int road_rad = 3; //+ (biome / 10);
		int numPoints = 200 - biome;
		initPoisson(numPoints, 0.00005f);
		for(int i = 0; i < poisson.size(); i++){
			if((poisson[i].x > road_rad || poisson[i].x <= -road_rad) && (poisson[i].y > road_rad || poisson[i].y <= -road_rad)){
				
				float reach = (100-biome - 10) / 10;
				int height = randInt(reach, reach + 10);
				glm::vec3 scale = glm::vec3(randInt(1, 3), height, randInt(1, 3));
				
				int type = randInt(CITYTEX, LASTCITYTEX);
				textures[type]->bind(prog->getUniform("Texture0"));
				SetMaterial(prog, 1);
				
				glm::vec3 curr_pos = glm::vec3(pos.x + poisson[i].x, pos.y + height/2, pos.z + poisson[i].y);
				drawCube(Model, prog, meshes[0], curr_pos, scale, temp);
			}
		}
	}
	else{
		
		// int numPoints = BLOCKSIZE*BLOCKSIZE;
		// initPoisson(numPoints, -1.0f);
		// for(int i = 0; i < numPoints; i++){
			// glm::vec3 tree_pos = glm::vec3(pos.x + poisson[i].x, 0.1f, pos.z + poisson[i].y);
			// if(randInt() <= biome){
				// int rand = randInt();
				// if(rand >= 20){	
					// drawTree(Model, prog, tree_pos, meshes[1], meshes[2], textures[0], textures[1], false);
				// }else if (rand >= 10){
					// drawRock(Model, prog, meshes[3], textures[2], glm::vec3(tree_pos.x, -1.05f, tree_pos.z), (3.0 + randFloat()), randInt(0, 16), randInt(0, 31));
				// }
			// }
		
		//bool turbines = (randInt() >= biome) ? true : false;
		
		for(int x = (pos.x - BLOCKSIZE/2); x < (pos.x + BLOCKSIZE/2); x++){
			for(int z = (pos.z - BLOCKSIZE/2); z < (pos.z + BLOCKSIZE/2); z++){
				
				if(randInt() >= biome){
					glm::vec3 tree_pos = glm::vec3(x + randFloat(2), 0.1f, z + randFloat(2));
					//int rand = turbines ? randInt();
					int rand = randInt();
					if(rand >= 20){	
						drawTree(Model, prog, tree_pos, meshes[1], meshes[2], textures[0], textures[1], false);
					}else if(rand >= 10){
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

void Block::initPoisson(int numPoints, float minDist){
	if(!setPoisson){
		PoissonGenerator::DefaultPRNG PRNG;
		const auto poisson_gen = PoissonGenerator::generatePoissonPoints( numPoints, PRNG, false, 30, minDist );
		// float min_x = 0;
		// float max_x = 0;
		// float min_y = 0;
		// float max_y = 0;
		for(int i = 0; i < poisson_gen.size(); i++){
			float x = 2 * poisson_gen[i].x - 1;
			float y = 2 * poisson_gen[i].y - 1;
			poisson.push_back(glm::vec2(x * BLOCKSIZE/2, y * BLOCKSIZE/2));
			//poisson.push_back(glm::vec2(poisson_gen[i].x, poisson_gen[i].y));
			//printf("%d - %d: %f %f\n", seed, i, poisson[i].x, poisson[i].y);
			// min_x = MIN(min_x, poisson_gen[i].x);
			// max_x = MAX(max_x, poisson_gen[i].x);
			// min_y = MIN(min_y, poisson_gen[i].y);
			// max_y = MAX(max_y, poisson_gen[i].y);
		}
		//printf("%d: %f, %f, %f, %f\n", seed, min_x, max_x, min_y, max_y);
		setPoisson = true;
	}
}

float Block::randFloat(float divisor){
	return (((float)(rand()) / (float)(RAND_MAX)) * 2 - 1) / divisor;
}

int Block::randInt(int min, int max){	// inclusive
	return (rand() % (max - min + 1)) + min;
}
