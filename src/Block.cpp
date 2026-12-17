#include "Block.h"

#include "PoissonGenerator.h"
#define POISSON_PROGRESS_INDICATOR 1

// Always called 
void Block::draw(
	std::shared_ptr<MatrixStack> Model, 
	std::shared_ptr<Program> prog,
	float time,
	int b
){
	srand(seed);
	if(!setBiome){ // set biome indicator if not already (first draw)
		biome = b;
		setBiome = true;
	}
	drawTex(Model, prog, time);
	first = false;
}

void Block::drawTex(
	std::shared_ptr<MatrixStack> Model, 
	std::shared_ptr<Program> prog,
	float time
){
	//if(biome < THRESHOLD){
	if(false){
		textures[ROAD_TEX]->bind(prog->getUniform("Texture0"));
		drawCube(Model, prog, meshes[0], pos, glm::vec3(1.0f * BLOCKSIZE, 0.5f, 1.0f * BLOCKSIZE), 5);
	
		float road_rad = 5.0f;
		int numPoints = 500;
		float dist = 5.0f + (biome / 25);
		initPoisson(numPoints, dist);
		
		for(int i = 0; i < poisson.size(); i++){
			if((poisson[i].x > road_rad || poisson[i].x <= -road_rad) && (poisson[i].y > road_rad || poisson[i].y <= -road_rad)){
				
				float reach = (90 - biome) / 10;
				int height = randInt(reach, reach + 5);
				int scale = (height <= HEIGHT_THRESHOLD) ? randInt(4,6) : randInt(4,7);
				int type = (height <= HEIGHT_THRESHOLD) ? randInt(HOUSETEX, LASTHOUSETEX) : randInt(CITYTEX, LASTCITYTEX);
				textures[type]->bind(prog->getUniform("Texture0"));
				int mat = (height <= HEIGHT_THRESHOLD) ? BRICK_BP : PEARL_BP;
				
				glm::vec3 curr_pos = glm::vec3(pos.x + poisson[i].x, pos.y + height/2, pos.z + poisson[i].y);
				for(int h = 0; h < height; h++){
					drawCube(Model, prog, meshes[CUBE_MESH], glm::vec3(curr_pos.x, h * scale, curr_pos.z), glm::vec3(scale), mat);
				}
			}
		}
	}
	else{

		int density = biome; //(biome - THRESHOLD) / 5;
		
		bool turbines = (randInt() <= 5) && (density <= 40);
		int count = 0;
		glm::vec3 last_turbine = glm::vec3(0, -100, 0);
		
		// for(int x = (pos.x - BLOCKSIZE/2); x < (pos.x + BLOCKSIZE/2); x++){
			// for(int z = (pos.z - BLOCKSIZE/2); z < (pos.z + BLOCKSIZE/2); z++){
		for(int x = 0; x < BLOCKSIZE; x++){
			for(int z = 0; z < BLOCKSIZE; z++){
				
				if(randInt() <= density){		// should we draw something here ?
					
					float off1 = randFloat(2);
					float off2 = randFloat(2);
					
					glm::vec3 local_pos = glm::vec3(x - BLOCKSIZE / 2.0f + off1, 1.5f, z - BLOCKSIZE / 2.0f + off2);
					glm::vec3 tree_pos = pos + local_pos;
					
					int rand = randInt();
					
					if(turbines && rand >= 90 && count <= 8 && (glm::distance(last_turbine, tree_pos) > 5.0f)){
						textures[TURBINE_TEX]->bind(prog->getUniform("Texture0"));
						drawTurbine(Model, prog, meshes[TURBINE_MESH], tree_pos, time + randFloat());
						last_turbine = tree_pos;
						count++;
					}
					else if(randInt(0, 400) == 0){
						drawSunflower(Model, prog, tree_pos, meshes[SUNF_MESH], meshes[SUNF_MESH +1], textures[ROCK_TEX], textures[TURBINE_TEX]);
						if(first){
							coll.push_back(local_pos);
							//printf("block add: %f, %f\n", local_pos.x, local_pos.z);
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

void Block::initPoisson(int numPoints, float minDist){
	if(!setPoisson){
		float dist = (minDist > 0) ? (minDist / (float)BLOCKSIZE) : -1.0f;
		PoissonGenerator::DefaultPRNG PRNG(seed);
		const auto poisson_gen = PoissonGenerator::generatePoissonPoints( numPoints, PRNG, false, 30, dist );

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
