/*
 * Program 3 base code - includes modifications to shape and initGeom in preparation to load
 * multi shape objects 
 * CSC 471 Cal Poly Z. Wood + S. Sueda + I. Dunn
 */

#include <iostream>
#include <glad/glad.h>
#include <chrono>
#include <ctime>
#include <cstdlib>
#include <algorithm>
#include <cmath>

#include "GLSL.h"
#include "Program.h"
#include "Shape.h"
#include "MatrixStack.h"
#include "WindowManager.h"
#include "Texture.h"
#include "Mesh.h"
#include "MeshDrawer.h"
#include "Material.h"
#include "Mover.h"

#define TINYOBJLOADER_IMPLEMENTATION
#include <tiny_obj_loader/tiny_obj_loader.h>

#include <glm/gtc/type_ptr.hpp>
#include <glm/gtc/matrix_transform.hpp>

#define PI 3.14159265358979323846

using namespace std;
using namespace glm;

class Application : public EventCallbacks
{

public:

	WindowManager * windowManager = nullptr;

	std::shared_ptr<Program> texProg, shadow;
	
	vector<Mesh> meshes;
	vector<shared_ptr<Texture>> textures;
	
	Mesh cube, sphere, tree_trunk, tree_leaf, rock, turbine;

	GLuint GrndBuffObj, GrndNorBuffObj, GrndTexBuffObj, GIndxBuffObj;
	int g_GiboLen;
	GLuint GroundVertexArrayID;
	
	shared_ptr<Texture> tex_ground, tex_sky, tex_bark, tex_leaf, tex_rock, white_tile, road;
	shared_ptr<Texture> u1, u2, u3, u4, u5, u6, u7, u8, h1, h2, h3, h4;
	
	vec3 lightDirection = vec3(-0.2f, -1.0f, 0.8f);

	// camera
	vec3 eye = vec3(BLOCKSIZE/2, 0.0f, BLOCKSIZE/2); // vec3(0.0f, 0.0f, 0.0f); // (starting) position
	vec3 center = vec3(0.0f, 0.0f, -1.0f); // "target" / front
	vec3 up = vec3(0.0f, 1.0f, 0.0f); // right axis
	float cam_pitch = 0.0f; // phi
	float cam_yaw = -90.0f; // theta
	bool first_pos = true;
	bool grounded = true;
	
	// camera vars
	float cam_speed_factor = 100.0f;//50.0f; //25.0f;
	float cam_sens = 0.1f;

	// cursor 
	float lastX = 0;
	float lastY = 0;
	
	// time keeping
	float time_delta = 0.0f;
	float time_last = 0.0f;
	
	// misc
	float sTheta = 0; // animation time

	vec3 biome_coords = vec3(0, 0, 0);
	float biome = 0;
	int biome_increment = 10;
	
	Mover mover;	// block/chunk manager
	
	vector<vec3> collisions;
	
	bool first = true;
	
	void keyCallback(GLFWwindow *window, int key, int scancode, int action, int mods)
	{
		float camSpeed = cam_speed_factor * time_delta;
		
		if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
		{
			glfwSetWindowShouldClose(window, GL_TRUE);
		}
		if (key == GLFW_KEY_A && action == GLFW_PRESS) {
			eye -= normalize(cross(center, up)) * camSpeed;
		}
		if (key == GLFW_KEY_D && action == GLFW_PRESS) {
			eye += normalize(cross(center, up)) * camSpeed;
		}
		if (key == GLFW_KEY_W && action == GLFW_PRESS) {
			eye += camSpeed * center;
		}
		if (key == GLFW_KEY_S && action == GLFW_PRESS) {
			eye -= camSpeed * center;
		}
		if (key == GLFW_KEY_Z && action == GLFW_PRESS) {
			glPolygonMode( GL_FRONT_AND_BACK, GL_LINE );
		}
		if (key == GLFW_KEY_Z && action == GLFW_RELEASE) {
			glPolygonMode( GL_FRONT_AND_BACK, GL_FILL );
		}
		if (key == GLFW_KEY_R && action == GLFW_PRESS) {
			grounded = !grounded;
			cout << "Flight toggled: "<< !grounded << endl;
		}
		if(grounded){
			eye[1] = 0.0f; // keep on y-axis
		}
		if((key == GLFW_KEY_A || key == GLFW_KEY_W || key == GLFW_KEY_D || key == GLFW_KEY_S) && action == GLFW_PRESS){
			cout << "Eye position: " << eye.x << " " << eye.y << " "  << eye.z << " " << endl;
		}
		if(action == GLFW_PRESS){
			checkPosition();
		}
		if (key == GLFW_KEY_L && action == GLFW_PRESS) {
			printf("Check coll\n");
			for(int i = 0; i < collisions.size(); i++){
				printf("Check coll: (%f, %f, %f)\n", collisions[i].x, collisions[i].y, collisions[i].z);
			}
			for(int i = 0; i < mover.field[10].coll.size(); i++){
				printf("Check 10 coll: (%f, %f, %f)\n", mover.field[10].coll[i].x, mover.field[10].coll[i].y, mover.field[10].coll[i].z);
			}
		}
	}

	void mouseCallback(GLFWwindow *window, int button, int action, int mods)
	{
		double posX, posY;
		if (action == GLFW_PRESS)
		{
			glfwGetCursorPos(window, &posX, &posY);
			cout << "Mouse click: Pos X " << posX <<  " Pos Y " << posY << endl;
		}
	}
	
	void cursorPositionCallback(GLFWwindow *window, double posX, double posY)
	{
		if(first_pos){
			lastX = posX;
			lastY = posY;
			first_pos = false;
		}
		
		float off_x = posX - lastX;
		float off_y = posY - lastY;
		lastX = posX;
		lastY = posY;
		
		off_x *= cam_sens;
		off_y *= cam_sens;
		
		cam_yaw += off_x;
		cam_pitch += off_y;
		
		if(cam_pitch > 79.5f){ cam_pitch = 79.5f; }
		if(cam_pitch < -79.5f){ cam_pitch = -79.5f; }
		
		vec3 dir = calc_cam_direction(cam_pitch, cam_yaw);
		center = normalize(dir);
	}
	
	void resizeCallback(GLFWwindow *window, int width, int height)
	{
		glViewport(0, 0, width, height);
	}

	void init(const std::string& resourceDirectory)
	{
		GLSL::checkVersion();

		// Set background color.
		glClearColor(.855f, .886f, .89f, 1.0f);
		// Enable z-buffer test.
		glEnable(GL_DEPTH_TEST);

		// Initialize the GLSL program that we will use for texture mapping
		texProg = make_shared<Program>();
		texProg->setVerbose(true);
		texProg->setShaderNames(resourceDirectory + "/shaders/tex_vert.glsl", resourceDirectory + "/shaders/tex_frag0.glsl");
		texProg->init();
		texProg->addUniform("P");
		texProg->addUniform("V");
		texProg->addUniform("M");
		texProg->addUniform("Texture0");
		texProg->addUniform("flip");
		texProg->addUniform("bp");
		texProg->addUniform("MatAmb");
		texProg->addUniform("MatDif");
		texProg->addUniform("MatSpec");
		texProg->addUniform("MatShine");
		texProg->addUniform("lightColor");
		texProg->addUniform("lightDir");
		texProg->addAttribute("vertPos");
		texProg->addAttribute("vertNor");
		texProg->addAttribute("vertTex");
		
		// shadow texture
		shadow = make_shared<Program>();
		shadow->setVerbose(true);
		shadow->setShaderNames(resourceDirectory + "/shaders/simple_vert.glsl", resourceDirectory + "/shaders/shadow_frag.glsl");
		shadow->init();
		shadow->addUniform("P");
		shadow->addUniform("V");
		shadow->addUniform("M");
		shadow->addAttribute("vertPos");
		shadow->addAttribute("vertNor");

		//read in and load the texture
		tex_ground = make_shared<Texture>();
  		tex_ground->setFilename(resourceDirectory + "/textures/ground19.jpg");
  		tex_ground->init();
  		tex_ground->setUnit(0);
  		tex_ground->setWrapModes(GL_MIRRORED_REPEAT, GL_MIRRORED_REPEAT);
		
		tex_sky = make_shared<Texture>();
  		tex_sky->setFilename(resourceDirectory + "/textures/fog.jpg");
  		tex_sky->init();
  		tex_sky->setUnit(1);
  		tex_sky->setWrapModes(GL_CLAMP_TO_EDGE, GL_CLAMP_TO_EDGE);
		
		tex_bark = make_shared<Texture>();
		tex_bark->setFilename(resourceDirectory + "/textures/bark.jpg");
  		tex_bark->init();
  		tex_bark->setUnit(2);
  		tex_bark->setWrapModes(GL_REPEAT, GL_REPEAT);
		
		tex_leaf = make_shared<Texture>();
  		tex_leaf->setFilename(resourceDirectory + "/textures/leaftex.jpg");
  		tex_leaf->init();
  		tex_leaf->setUnit(3);
  		tex_leaf->setWrapModes(GL_CLAMP_TO_EDGE, GL_CLAMP_TO_EDGE);
		
		tex_rock = make_shared<Texture>();
  		tex_rock->setFilename(resourceDirectory + "/textures/mountainrock.jpg");
  		tex_rock->init();
  		tex_rock->setUnit(4);
  		tex_rock->setWrapModes(GL_REPEAT, GL_REPEAT);
		
		white_tile = make_shared<Texture>();
  		white_tile->setFilename(resourceDirectory + "/textures/white_tile.jpg");
  		white_tile->init();
  		white_tile->setUnit(5);
  		white_tile->setWrapModes(GL_REPEAT, GL_REPEAT);
		
		u1 = make_shared<Texture>();
  		u1->setFilename(resourceDirectory + "/textures/windows.jpg");
  		u1->init();
  		u1->setUnit(6);
  		u1->setWrapModes(GL_REPEAT, GL_REPEAT);
		
		u2 = make_shared<Texture>();
  		u2->setFilename(resourceDirectory + "/textures/windows2.jpg");
  		u2->init();
  		u2->setUnit(7);
  		u2->setWrapModes(GL_REPEAT, GL_REPEAT);
		
		u3 = make_shared<Texture>();
  		u3->setFilename(resourceDirectory + "/textures/windows3.jpg");
  		u3->init();
  		u3->setUnit(8);
  		u3->setWrapModes(GL_REPEAT, GL_REPEAT);
		
		u4 = make_shared<Texture>();
  		u4->setFilename(resourceDirectory + "/textures/windows4.jpg");
  		u4->init();
  		u4->setUnit(9);
  		u4->setWrapModes(GL_REPEAT, GL_REPEAT);
		
		u5 = make_shared<Texture>();
  		u5->setFilename(resourceDirectory + "/textures/windows5.jpg");
  		u5->init();
  		u5->setUnit(10);
  		u5->setWrapModes(GL_REPEAT, GL_REPEAT);
		
		u6 = make_shared<Texture>();
  		u6->setFilename(resourceDirectory + "/textures/windows6.jpg");
  		u6->init();
  		u6->setUnit(11);
  		u6->setWrapModes(GL_REPEAT, GL_REPEAT);
		
		u7 = make_shared<Texture>();
  		u7->setFilename(resourceDirectory + "/textures/windows7.jpg");
  		u7->init();
  		u7->setUnit(12);
  		u7->setWrapModes(GL_REPEAT, GL_REPEAT);
		
		u8 = make_shared<Texture>();
  		u8->setFilename(resourceDirectory + "/textures/windows8.jpg");
  		u8->init();
  		u8->setUnit(13);
  		u8->setWrapModes(GL_REPEAT, GL_REPEAT);
		
		road = make_shared<Texture>();
  		road->setFilename(resourceDirectory + "/textures/road13.jpg");
  		road->init();
  		road->setUnit(14);
  		road->setWrapModes(GL_REPEAT, GL_REPEAT);
		
		h1 = make_shared<Texture>();
  		h1->setFilename(resourceDirectory + "/textures/brick.jpg");
  		h1->init();
  		h1->setUnit(15);
  		h1->setWrapModes(GL_REPEAT, GL_REPEAT);
		
		h2 = make_shared<Texture>();
  		h2->setFilename(resourceDirectory + "/textures/yellow.jpg");
  		h2->init();
  		h2->setUnit(16);
  		h2->setWrapModes(GL_REPEAT, GL_REPEAT);
		
		h3 = make_shared<Texture>();
  		h3->setFilename(resourceDirectory + "/textures/grey.jpg");
  		h3->init();
  		h3->setUnit(17);
  		h3->setWrapModes(GL_REPEAT, GL_REPEAT);
		
		h4 = make_shared<Texture>();
  		h4->setFilename(resourceDirectory + "/textures/beige.jpg");
  		h4->init();
  		h4->setUnit(18);
  		h4->setWrapModes(GL_REPEAT, GL_REPEAT);
		
		textures.push_back(tex_bark); 	// 0
		textures.push_back(tex_leaf); 	// 1
		textures.push_back(tex_rock); 	// 2
		textures.push_back(white_tile);	// 3
		
		// highrise textures
		textures.push_back(u1);			// 4
		textures.push_back(u2);
		textures.push_back(u3);
		textures.push_back(u4);
		textures.push_back(u5);
		textures.push_back(u6);
		textures.push_back(u7);
		textures.push_back(u8);			// 11
		
		textures.push_back(road);		// 12
		
		// residential
		textures.push_back(h1);			// 13
		textures.push_back(h2);
		textures.push_back(h3);
		textures.push_back(h4);			// 16
	}

	void initGeom(const std::string& resourceDirectory)
	{
		cube.load(resourceDirectory, "/tex_cube.obj");
		sphere.load(resourceDirectory, "/sphereWTex.obj");
		tree_trunk.load(resourceDirectory, "/maple_stem.obj");
		tree_leaf.load(resourceDirectory, "/maple_leaves.obj");
		rock.load(resourceDirectory, "/rock.obj");
		turbine.load(resourceDirectory, "/turbine.obj");
		
		meshes.push_back(cube); 		// 0
		meshes.push_back(tree_trunk); 	// 1 
		meshes.push_back(tree_leaf); 	// 2
		meshes.push_back(rock);		 	// 3
		meshes.push_back(turbine);		// 4
		
		initGround();
	}
	
	void initMover()
	{
		mover.meshes = meshes;
		mover.textures = textures;
		mover.initField();
		//mover.fieldInfo();
	}
	
	vec3 calc_cam_direction(float pitch, float yaw)
	{
		vec3 cam_dir;
		cam_dir.x = (cos(radians(yaw)) * cos(radians(pitch)));
		cam_dir.y = sin(radians(pitch));
		cam_dir.z = sin(radians(yaw)) * cos(radians(pitch));
		return cam_dir;
	}
	
	//directly pass quad for the ground to the GPU
	void initGround()
	{

		float g_groundSize = 70;
		float g_groundY = -0.25f;
		float tiles = 30.0f; // times texture repeats

  		// A x-z plane at y = g_groundY of dimension [-g_groundSize, g_groundSize]^2
		float GrndPos[] = {
			-g_groundSize, g_groundY, -g_groundSize,
			-g_groundSize, g_groundY,  g_groundSize,
			g_groundSize, g_groundY,  g_groundSize,
			g_groundSize, g_groundY, -g_groundSize
		};

		float GrndNorm[] = {
			0, 1, 0,
			0, 1, 0,
			0, 1, 0,
			0, 1, 0,
			0, 1, 0,
			0, 1, 0
		};

		static GLfloat GrndTex[] = {
      		0, 0, // back
      		0, tiles,
      		tiles, tiles,
      		tiles, 0 };

      	unsigned short idx[] = {0, 1, 2, 0, 2, 3};

		//generate the ground VAO
      	glGenVertexArrays(1, &GroundVertexArrayID);
      	glBindVertexArray(GroundVertexArrayID);

      	g_GiboLen = 6;
      	glGenBuffers(1, &GrndBuffObj);
      	glBindBuffer(GL_ARRAY_BUFFER, GrndBuffObj);
      	glBufferData(GL_ARRAY_BUFFER, sizeof(GrndPos), GrndPos, GL_STATIC_DRAW);

      	glGenBuffers(1, &GrndNorBuffObj);
      	glBindBuffer(GL_ARRAY_BUFFER, GrndNorBuffObj);
      	glBufferData(GL_ARRAY_BUFFER, sizeof(GrndNorm), GrndNorm, GL_STATIC_DRAW);

      	glGenBuffers(1, &GrndTexBuffObj);
      	glBindBuffer(GL_ARRAY_BUFFER, GrndTexBuffObj);
      	glBufferData(GL_ARRAY_BUFFER, sizeof(GrndTex), GrndTex, GL_STATIC_DRAW);

      	glGenBuffers(1, &GIndxBuffObj);
     	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, GIndxBuffObj);
      	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(idx), idx, GL_STATIC_DRAW);
      }

	//code to draw the ground plane
    void drawGround(shared_ptr<Program> curS)
	{
     	curS->bind();
     	glBindVertexArray(GroundVertexArrayID);
     	tex_ground->bind(curS->getUniform("Texture0"));
		//draw the ground plane 
  		SetModel(vec3(0, -1, 0), 0, 0, 1, curS);
  		glEnableVertexAttribArray(0);
  		glBindBuffer(GL_ARRAY_BUFFER, GrndBuffObj);
  		glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, 0);

  		glEnableVertexAttribArray(1);
  		glBindBuffer(GL_ARRAY_BUFFER, GrndNorBuffObj);
  		glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 0, 0);

  		glEnableVertexAttribArray(2);
  		glBindBuffer(GL_ARRAY_BUFFER, GrndTexBuffObj);
  		glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 0, 0);

   		// draw!
  		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, GIndxBuffObj);
  		glDrawElements(GL_TRIANGLES, g_GiboLen, GL_UNSIGNED_SHORT, 0);

  		glDisableVertexAttribArray(0);
  		glDisableVertexAttribArray(1);
  		glDisableVertexAttribArray(2);
  		curS->unbind();
     }

	/* helper function to set model trasnforms */
  	void SetModel(vec3 trans, float rotY, float rotX, float sc, shared_ptr<Program> curS) {
  		mat4 Trans = glm::translate( glm::mat4(1.0f), trans);
  		mat4 RotX = glm::rotate( glm::mat4(1.0f), rotX, vec3(1, 0, 0));
  		mat4 RotY = glm::rotate( glm::mat4(1.0f), rotY, vec3(0, 1, 0));
  		mat4 ScaleS = glm::scale(glm::mat4(1.0f), vec3(sc));
  		mat4 ctm = Trans*RotX*RotY*ScaleS;
  		glUniformMatrix4fv(curS->getUniform("M"), 1, GL_FALSE, value_ptr(ctm));
  	}

	void setModel(std::shared_ptr<Program> prog, std::shared_ptr<MatrixStack>M) {
		glUniformMatrix4fv(prog->getUniform("M"), 1, GL_FALSE, value_ptr(M->topMatrix()));
   	}
	
	void setView(shared_ptr<Program> shader, bool follow) {
		mat4 viewer = lookAt(eye, center + eye, up);
		if(follow){
			viewer = mat4(mat3(viewer));
		}
  		glUniformMatrix4fv(shader->getUniform("V"), 1, GL_FALSE, value_ptr(viewer));
	}
	
	void setLightDir(shared_ptr<Program> shader){
		glUniform3f(shader->getUniform("lightDir"), -0.8f, -1.0f, -0.5f);
	}
	
	void checkPosition(){
		if(eye.z <= -BLOCKSIZE){
			biome_coords.z -= biome_increment;
			updateBiome();
			printf("Blocking towards -Z. Biome: (%f, %f) %f\n", biome_coords.x, biome_coords.z, biome);
			mover.move('z', 0);
			eye.z = 0.0f;
			c();
		}
		else if (eye.z >= BLOCKSIZE){
			biome_coords.z += biome_increment;
			updateBiome();
			printf("Blocking towards +Z. Biome: (%f, %f) %f\n", biome_coords.x, biome_coords.z, biome);
			mover.move('z', 1);
			eye.z = 0.0f;
			c();
		}
		
		if(eye.x <= -BLOCKSIZE){
			biome_coords.x -= biome_increment;
			updateBiome();
			printf("Blocking towards -X. Biome: (%f, %f) %f\n", biome_coords.x, biome_coords.z, biome);
			mover.move('x', 0);
			eye.x = 0.0f;
			c();
		}
		else if (eye.x >= BLOCKSIZE){
			biome_coords.x += biome_increment;
			updateBiome();
			printf("Blocking towards +X. Biome: (%f, %f) %f\n", biome_coords.x, biome_coords.z, biome);
			mover.move('x', 1);
			eye.x = 0.0f;
			c();
		}
		checkCollisions();
	}
	
	void updateBiome(){
		// distance from center (origin)
		biome = (float)sqrt((biome_coords.x * biome_coords.x) + (biome_coords.z * biome_coords.z));
	}
	
	void checkCollisions(){
		// if(eye.x >= 0 && eye.z >= 0){ 		// pos pos ... 10
			// collisions = updateCollisions(10, vec3(1, 1, 1));
		// }
		// else if(eye.x < 0 && eye.z >= 0){	// negative pos ... 9
			// collisions = updateCollisions(9, vec3(-1, 1, 1));
		// }
		// else if (eye.x < 0 && eye.z < 0){	// negative negative ... 5
			// collisions = updateCollisions(5, vec3(-1, 1, -1));
		// }
		// else if (eye.x >= 0 && eye.z < 0){	// pos negative ... 6
			// collisions = updateCollisions(6, vec3(1, 1, -1));
		// }

		for(int i = 0; i < collisions.size(); i++){
			if(
			(abs(eye.x - collisions[i].x) < 1.0f) &&
			(abs(eye.y - collisions[i].y) < 2.0f) &&
			(abs(eye.z - collisions[i].z) < 1.0f)){
				printf("COLLISION W/ (%f, %f, %f)\n", collisions[i].x, collisions[i].y, collisions[i].z);
			}
		}
	}
	
	void c(void){
		collisions.clear();
		updateCollisions(10, vec3(1, 1, 1));
		updateCollisions(9, vec3(-1, 1, 1));
		updateCollisions(5, vec3(-1, 1, -1));
		updateCollisions(6, vec3(1, 1, -1));
	}
	
	void updateCollisions(int block, vec3 pos){
		printf("Updating points with block %d\n", block);
		for (int i = 0; i < (mover.field[block].coll).size(); i++){
			vec3 point = mover.field[block].coll[i];
			//vec3 world_point = vec3((point.x + pos.x), (point.y + pos.y), (point.z + pos.z));
			//vec3 world_point = vec3((point.x + mover.field[block].getPos().x), 1.0f, (point.z + mover.field[block].getPos().z));
			vec3 world_point = vec3((point.x * pos.x), 1.0f, (point.z * pos.z));
			collisions.push_back(world_point);
			printf("Coll point: (%f, %f, %f) -> (%f, %f, %f)\n", point.x, point.y, point.z, world_point.x, world_point.y, world_point.z);
		}
	}
	
	/*
	vector<vec3> updateCollisions(int block, vec3 pos){
		vector<vec3> points;
		printf("Updating points with block %d\n", block);
		for (int i = 0; i < (mover.field[block].coll).size(); i++){
			vec3 point = mover.field[block].coll[i];
			//vec3 world_point = vec3((point.x + pos.x), (point.y + pos.y), (point.z + pos.z));
			//vec3 world_point = vec3((point.x + mover.field[block].getPos().x), 1.0f, (point.z + mover.field[block].getPos().z));
			vec3 world_point = vec3((point.x * pos.x), 1.0f, (point.z * pos.z));
			points.push_back(world_point);
			//printf("Coll point: (%f, %f, %f) -> (%f, %f, %f)\n", point.x, point.y, point.z, world_point.x, world_point.y, world_point.z);
		}
		return points;
	}
	*/
	void render() {
		// Get current frame buffer size.
		int width, height;
		glfwGetFramebufferSize(windowManager->getHandle(), &width, &height);
		glViewport(0, 0, width, height);
		// Clear framebuffer
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		//Use the matrix stack for Lab 6
		float aspect = width/(float)height;
		// Create the matrix stacks - please leave these alone for now
		auto Projection = make_shared<MatrixStack>();
		auto Model = make_shared<MatrixStack>();
		// Apply perspective projection.
		Projection->pushMatrix();
		Projection->perspective(45.0f, aspect, 0.01f, 100.0f);
		
		// ground
		if(biome > THRESHOLD - 30){
			texProg->bind();
			glUniformMatrix4fv(texProg->getUniform("P"), 1, GL_FALSE, value_ptr(Projection->topMatrix()));
			setView(texProg, false);
			glUniformMatrix4fv(texProg->getUniform("M"), 1, GL_FALSE, value_ptr(Model->topMatrix()));
			glUniform3f(texProg->getUniform("lightColor"), 1.0f, 1.0f, 1.0f);
			setLightDir(texProg);
			glUniform1i(texProg->getUniform("flip"), 0);
			glUniform1i(texProg->getUniform("bp"), 0);
			drawGround(texProg);		
			texProg->unbind();
		}
		
		texProg->bind();
		glUniformMatrix4fv(texProg->getUniform("P"), 1, GL_FALSE, value_ptr(Projection->topMatrix()));
		setView(texProg, false);
		glUniformMatrix4fv(texProg->getUniform("M"), 1, GL_FALSE, value_ptr(Model->topMatrix()));
		glUniform3f(texProg->getUniform("lightColor"), 1.0f, 1.0f, 1.0f);
		glUniform3f(texProg->getUniform("lightDir"), -0.2f, -1.0f, -0.8f);
		glUniform1i(texProg->getUniform("flip"), 0);
		glUniform1i(texProg->getUniform("bp"), 1);
		
		mover.draw(Model, texProg, sTheta, biome);

		texProg->unbind();
		
		glDepthMask(GL_FALSE);
		texProg->bind();
		glUniformMatrix4fv(texProg->getUniform("P"), 1, GL_FALSE, value_ptr(Projection->topMatrix()));
		setView(texProg, true);
		glUniformMatrix4fv(texProg->getUniform("M"), 1, GL_FALSE, value_ptr(Model->topMatrix()));
		glUniform3f(texProg->getUniform("lightColor"), 1.0f, 1.0f, 1.0f);
		glUniform3f(texProg->getUniform("lightDir"), -0.2f, -1.0f, -0.8f);
		glUniform1i(texProg->getUniform("flip"), 1);
		glUniform1i(texProg->getUniform("bp"), 0);
		tex_sky->bind(texProg->getUniform("Texture0"));
		Model->pushMatrix();	 // skybox sphere
		Model->scale(vec3(80.0));
		setModel(texProg, Model);
		sphere.mesh[0]->draw(texProg); // draw skybox
		Model->popMatrix();
		texProg->unbind();
		glDepthMask(GL_TRUE);

		Projection->popMatrix();
		
		//sTheta = (float)sin(glfwGetTime());
		sTheta = (float)glfwGetTime();
		float current = glfwGetTime();
		time_delta = current - time_last;
		time_last = current;
	}
};

int main(int argc, char *argv[])
{
	// Where the resources are loaded from
	std::string resourceDir = "../resources";
	
	srand(time(0));

	if (argc >= 2)
	{
		resourceDir = argv[1];
	}

	Application *application = new Application();

	// Your main will always include a similar set up to establish your window
	// and GL context, etc.

	WindowManager *windowManager = new WindowManager();
	windowManager->init(640, 480);
	windowManager->setEventCallbacks(application);
	application->windowManager = windowManager;

	// This is the code that will likely change program to program as you
	// may need to initialize or set up different data and state

	application->init(resourceDir);
	application->initGeom(resourceDir);
	
	// init starter blocks
	application->initMover();

	// Loop until the user closes the window.
	while (! glfwWindowShouldClose(windowManager->getHandle()))
	{
		// Render scene.
		application->render();
		// Swap front and back buffers.
		glfwSwapBuffers(windowManager->getHandle());
		// Poll for and process events.
		glfwPollEvents();
	}

	// Quit program.
	windowManager->shutdown();
	return 0;
}
