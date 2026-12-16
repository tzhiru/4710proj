#include "Block.h"

#include "PoissonGenerator.h"
#define POISSON_PROGRESS_INDICATOR 1

#define THRESHOLD 50

// Always called 
void Block::draw(
	std::shared_ptr<MatrixStack> Model, 
	std::shared_ptr<Program> prog,
	float time,
	int progflag,
	int b
){
	//initPoisson(100, -1.0f);
	srand(seed);
	if(!setBiome){ // set biome indicator if not already (first draw)
		biome = b;
		setBiome = true;
	}
	if(progflag == 1){ // No texture
		drawUnTex(Model, prog);
	}else if(progflag == 2){ // Textured
		drawTex(Model, prog, time);
	}
	
	if(first){first = false;}
}

void Block::drawTex(
	std::shared_ptr<MatrixStack> Model, 
	std::shared_ptr<Program> prog,
	float time
){
	textures[rand() % 5]->bind(prog->getUniform("Texture0"));
	drawCube(Model, prog, meshes[0], pos, glm::vec3(1.0f * BLOCKSIZE, 0.5f, 1.0f * BLOCKSIZE), rand() % 5);
	//if(biome < THRESHOLD){
	if(false){
		int road_rad = 3; //+ (biome / 10);
		int numPoints = 200 - biome;
		initPoisson(numPoints, -1.0f);
		for(int i = 0; i < poisson.size(); i++){
			if((poisson[i].x > road_rad || poisson[i].x <= -road_rad) && (poisson[i].y > road_rad || poisson[i].y <= -road_rad)){
				
				float reach = (100 - biome - 10) / 10;
				int height = randInt(reach, reach + 10);
				glm::vec3 scale = glm::vec3(randInt(1, 3), height, randInt(1, 3));
				
				int type = randInt(CITYTEX, LASTCITYTEX);
				textures[type]->bind(prog->getUniform("Texture0"));
				SetMaterial(prog, 1);
				
				glm::vec3 curr_pos = glm::vec3(pos.x + poisson[i].x, pos.y + height/2, pos.z + poisson[i].y);
				drawCube(Model, prog, meshes[CUBE_MESH], curr_pos, scale, 1);
			}
		}
	}
	else{

		int density = biome / 5; // (biome - THRESHOLD) / 5;
		
		bool turbines = (randInt() <= 5) && (density <= 40);
		int count = 0;
		glm::vec3 last_turbine = glm::vec3(0, -100, 0);
		
		// for(int x = (pos.x - BLOCKSIZE/2); x < (pos.x + BLOCKSIZE/2); x++){
			// for(int z = (pos.z - BLOCKSIZE/2); z < (pos.z + BLOCKSIZE/2); z++){
		for(int x = 0; x < BLOCKSIZE; x++){
			for(int z = 0; z < BLOCKSIZE; z++){
				
				if(randInt() <= density){		// should we draw something here ?
					
					glm::vec3 local_pos = glm::vec3(x + randFloat(2), 0.1f, z + randFloat(2));
					glm::vec3 tree_pos = glm::vec3(x + (pos.x - BLOCKSIZE/2) + randFloat(2), 0.1f, z + (pos.z - BLOCKSIZE/2) + randFloat(2));
					int rand = randInt();
					
					if(turbines && rand >= 90 && count <= 8 && (glm::distance(last_turbine, tree_pos) > 5.0f)){
						textures[TURBINE_TEX]->bind(prog->getUniform("Texture0"));
						drawTurbine(Model, prog, meshes[TURBINE_MESH], tree_pos, time + randFloat());
						last_turbine = tree_pos;
						count++;
					}
					else if(rand >= 95){
						drawTree(Model, prog, tree_pos, meshes[TRUNK_MESH], meshes[LEAF_MESH], textures[TRUNK_TEX], textures[TURBINE_TEX], false);
						if(first){
							coll.push_back(local_pos);
							printf("block add: %f, %f\n", local_pos.x, local_pos.z);
						}
					}
					else if(rand >= 20){	
						drawTree(Model, prog, tree_pos, meshes[TRUNK_MESH], meshes[LEAF_MESH], textures[TRUNK_TEX], textures[LEAF_TEX], false);
					}
					else if(rand >= 10){
						drawRock(Model, prog, meshes[ROCK_MESH], textures[ROCK_TEX], glm::vec3(tree_pos.x, -1.05f, tree_pos.z), (3.0 + randFloat()), randInt(0, 16), randInt(0, 31));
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
	//drawCube(Model, prog, meshes[0], pos, glm::vec3(1.0f * BLOCKSIZE, 0.5f, 1.0f * BLOCKSIZE), temp);
}

void Block::initPoisson(int numPoints, float minDist){
	if(!setPoisson){
		PoissonGenerator::DefaultPRNG PRNG;
		const auto poisson_gen = PoissonGenerator::generatePoissonPoints( numPoints, PRNG, false, 30, minDist );
		for(int i = 0; i < poisson_gen.size(); i++){
			float x = 2 * poisson_gen[i].x - 1;
			float y = 2 * poisson_gen[i].y - 1;
			poisson.push_back(glm::vec2(x * BLOCKSIZE/2, y * BLOCKSIZE/2));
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
