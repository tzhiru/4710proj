/*
 * Program 3 base code - includes modifications to shape and initGeom in preparation to load
 * multi shape objects 
 * CSC 471 Cal Poly Z. Wood + S. Sueda + I. Dunn
 */

#include <iostream>
#include <glad/glad.h>
#include <chrono>

#include "GLSL.h"
#include "Program.h"
#include "Shape.h"
#include "MatrixStack.h"
#include "WindowManager.h"
#include "Texture.h"
#include "Mesh.h"
#include "Material.h"
#include "Bezier.h"
#include "Spline.h"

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

	// Shader programs
	std::shared_ptr<Program> prog, texProg, shadow;

	//our geometry
	shared_ptr<Shape> theBunny;
	Mesh comm, tower, tree, sign, sphere, tree_trunk, tree_leaf;

	//global data for ground plane - direct load constant defined CPU data to GPU (not obj)
	GLuint GrndBuffObj, GrndNorBuffObj, GrndTexBuffObj, GIndxBuffObj;
	int g_GiboLen;
	
	//ground VAO
	GLuint GroundVertexArrayID;

	shared_ptr<Texture> texture0, texture1, tex_bark, tex_leaf;
	
	vec3 lightDirection = vec3(-0.2f, -1.0f, -0.8f);

	// camera
	vec3 eye = vec3(0.0f, 0.0f, 3.0f); // position
	vec3 center = vec3(0.0f, 0.0f, -1.0f); // "target" / front
	vec3 up = vec3(0.0f, 1.0f, 0.0f); // right axis
	
	float cam_pitch = 0.0f; // phi
	float cam_yaw = -90.0f; // theta
	bool first_pos = true;
	
	float cam_speed_factor = 10.0f;
	float cam_sens = 0.1f;
	
	// camera tour
	Spline splinepath[2];
	bool goCamera = false;
	
	// cursor 
	float lastX = 0;
	float lastY = 0;
	
	// time keeping
	float time_delta = 0.0f;
	float time_last = 0.0f;
	
	//animation data
	float sTheta = 0;
	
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
		if (key == GLFW_KEY_G && action == GLFW_RELEASE) {
			goCamera = !goCamera;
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
	
	void cursorPositionCallback(GLFWwindow *window, double posX, double posY){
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

		// Initialize the GLSL program that we will use for local shading
		prog = make_shared<Program>();
		prog->setVerbose(true);
		prog->setShaderNames(resourceDirectory + "/shaders/simple_vert.glsl", resourceDirectory + "/shaders/simple_frag.glsl");
		prog->init();
		prog->addUniform("P");
		prog->addUniform("V");
		prog->addUniform("M");
		prog->addUniform("MatAmb");
		prog->addUniform("MatDif");
		prog->addUniform("MatSpec");
		prog->addUniform("MatShine");
		prog->addUniform("lightColor");
		prog->addUniform("lightDir");
		prog->addAttribute("vertPos");
		prog->addAttribute("vertNor");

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
		texture0 = make_shared<Texture>();
  		texture0->setFilename(resourceDirectory + "/textures/ground19.jpg");
  		texture0->init();
  		texture0->setUnit(0);
  		texture0->setWrapModes(GL_MIRRORED_REPEAT, GL_MIRRORED_REPEAT);
		
		texture1 = make_shared<Texture>();
  		texture1->setFilename(resourceDirectory + "/textures/fog.jpg");
  		texture1->init();
  		texture1->setUnit(1);
  		texture1->setWrapModes(GL_CLAMP_TO_EDGE, GL_CLAMP_TO_EDGE);
		
		tex_bark = make_shared<Texture>();
  		tex_bark->setFilename(resourceDirectory + "/textures/maple_bark.png");
  		tex_bark->init();
  		tex_bark->setUnit(2);
  		tex_bark->setWrapModes(GL_REPEAT, GL_REPEAT);
		
		tex_leaf = make_shared<Texture>();
  		tex_leaf->setFilename(resourceDirectory + "/textures/metal58.jpg");
  		tex_leaf->init();
  		tex_leaf->setUnit(3);
  		tex_leaf->setWrapModes(GL_CLAMP_TO_EDGE, GL_CLAMP_TO_EDGE);
		
		splinepath[0] = Spline(glm::vec3(-6,0,5), glm::vec3(-1,-5,5), glm::vec3(1, 5, 5), glm::vec3(2,0,5), 5);
        splinepath[1] = Spline(glm::vec3(2,0,5), glm::vec3(3,-2,5), glm::vec3(-0.25, 0.25, 5), glm::vec3(0,0,5), 5);
	}

	void initGeom(const std::string& resourceDirectory)
	{
		//EXAMPLE set up to read one shape from one obj file - convert to read several
		// Initialize mesh
		// Load geometry
 		// Some obj files contain material information. We'll ignore them for this assignment.
		
 		vector<tinyobj::shape_t> TOshapes;
 		vector<tinyobj::material_t> objMaterials;
 		string errStr;

		// Initialize bunny mesh.
		vector<tinyobj::shape_t> TOshapesB;
 		vector<tinyobj::material_t> objMaterialsB;
		//load in the mesh and make the shape(s)
 		bool rc = tinyobj::LoadObj(TOshapesB, objMaterialsB, errStr, (resourceDirectory + "/bunnyNoNorm.obj").c_str());
		if (!rc) {
			cerr << errStr << endl;
		} else {
			
			theBunny = make_shared<Shape>();
			theBunny->createShape(TOshapesB[0]);
			theBunny->measure();
			theBunny->init();
		}
		
		sphere.load(resourceDirectory, "/sphereWTex.obj");
		comm.load(resourceDirectory, "/comm.obj");
		//meshLoader(resourceDirectory, comm, "/comm.obj", commMin, commMax);
		//meshLoader(resourceDirectory, tower, "/tower.obj", towerMin, towerMax);
		//meshLoader(resourceDirectory, tree, "/maple.obj", treeMin, treeMax);
		//meshLoader(resourceDirectory, tree_trunk, "/maple_stem.obj", treeMin, treeMax);
		//meshLoader(resourceDirectory, tree_leaf, "/maple_leaves.obj", treeMin, treeMax);
		//meshLoader(resourceDirectory, sign, "/stop.obj", signMin, signMax);
		//meshLoader(resourceDirectory, sphere, "/sphereWTex.obj", sphMin, sphMax);
		
		//code to load in the ground plane (CPU defined data passed to GPU)
		initGround();
	}
	
	vec3 calc_cam_direction(float pitch, float yaw){
		vec3 cam_dir;
		cam_dir.x = (cos(radians(yaw)) * cos(radians(pitch)));
		cam_dir.y = sin(radians(pitch));
		cam_dir.z = sin(radians(yaw)) * cos(radians(pitch));
		return cam_dir;
	}
		
	void updateUsingCameraPath(float frametime)  {
		// tour currently only works once
		if (goCamera) {
			if(!splinepath[0].isDone()){
				splinepath[0].update(frametime);
				eye = splinepath[0].getPosition();
			}else if(!splinepath[1].isDone()){
				splinepath[1].update(frametime);
				eye = splinepath[1].getPosition();
			}else{
				goCamera = !goCamera;
			}
		}
   	}
	
	//directly pass quad for the ground to the GPU
	void initGround() {

		float g_groundSize = 75;
		float g_groundY = -0.25f;
		float tiles = 20.0f; // times texture repeats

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
    void drawGround(shared_ptr<Program> curS) {
     	curS->bind();
     	glBindVertexArray(GroundVertexArrayID);
     	texture0->bind(curS->getUniform("Texture0"));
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
	
	void setView(shared_ptr<Program> shader) {
		mat4 viewer = lookAt(eye, center + eye, up);
  		glUniformMatrix4fv(shader->getUniform("V"), 1, GL_FALSE, value_ptr(viewer));
	}
	
	void setLightDir(shared_ptr<Program> shader){
		glUniform3f(shader->getUniform("lightDir"), -0.8f, -1.0f, -0.5f);
	}
		
	void render(float frametime) {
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
		
		updateUsingCameraPath(frametime);

		// Draw the scene
		prog->bind();
		glUniformMatrix4fv(prog->getUniform("P"), 1, GL_FALSE, value_ptr(Projection->topMatrix()));
		setView(prog);
		setLightDir(prog);
		glUniform3f(prog->getUniform("lightColor"), 1.0f, 1.0f, 1.0f);
		
		// drawCommTower(Model, prog, comm, commMin, commMax, sTheta);
		// drawTower(Model, prog, tower, towerMin, towerMax);
		// drawSign(Model, prog, sign, signMin, signMax);

		prog->unbind();
		
		// shadow shader
		shadow->bind();
		glUniformMatrix4fv(shadow->getUniform("P"), 1, GL_FALSE, value_ptr(Projection->topMatrix()));
		setView(shadow);
		
		//drawTrees(Model, shadow, tree, true, treeMin, treeMax);
		//drawBunnies(Model, shadow, theBunny, true);

		shadow->unbind();
		
		//switch shaders to the texture mapping shader and draw the ground
		texProg->bind();
		glUniformMatrix4fv(texProg->getUniform("P"), 1, GL_FALSE, value_ptr(Projection->topMatrix()));
		setView(texProg);
		glUniformMatrix4fv(texProg->getUniform("M"), 1, GL_FALSE, value_ptr(Model->topMatrix()));
		glUniform3f(texProg->getUniform("lightColor"), 1.0f, 1.0f, 1.0f);
		setLightDir(texProg);
		glUniform1i(texProg->getUniform("flip"), 1);
		glUniform1i(texProg->getUniform("bp"), 0);
		drawGround(texProg);
		texProg->unbind();
		
		texProg->bind();
		glUniformMatrix4fv(texProg->getUniform("P"), 1, GL_FALSE, value_ptr(Projection->topMatrix()));
		setView(texProg);
		glUniformMatrix4fv(texProg->getUniform("M"), 1, GL_FALSE, value_ptr(Model->topMatrix()));
		glUniform3f(texProg->getUniform("lightColor"), 1.0f, 1.0f, 1.0f);
		glUniform3f(texProg->getUniform("lightDir"), -0.2f, -1.0f, -0.8f);
		glUniform1i(texProg->getUniform("flip"), 0);
		glUniform1i(texProg->getUniform("bp"), 0);
		texture1->bind(texProg->getUniform("Texture0"));
		
		Model->pushMatrix();	 // skybox sphere
		Model->scale(vec3(80.0));
		setModel(texProg, Model);
		sphere.mesh[0]->draw(texProg);
		Model->popMatrix();
		
		glUniform1i(texProg->getUniform("flip"), 1);
		glUniform1i(texProg->getUniform("bp"), 1);
		tex_bark->bind(texProg->getUniform("Texture0"));
		
		// Model->pushMatrix();
		// Model->scale(vec3((2.0f / maxExtent(treeMin, treeMax))));
		// setModel(texProg, Model);
		// for (auto shape : tree_trunk){shape->draw(texProg);}
		// Model->popMatrix();
		
		texProg->unbind();

		//animation update example
		sTheta = (float)sin(glfwGetTime());

		Projection->popMatrix();
		
		float current = glfwGetTime();
		time_delta = current - time_last;
		time_last = current;

	}
};

int main(int argc, char *argv[])
{
	// Where the resources are loaded from
	std::string resourceDir = "../resources";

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

	auto lastTime = chrono::high_resolution_clock::now();
	// Loop until the user closes the window.
	while (! glfwWindowShouldClose(windowManager->getHandle()))
	{
		// save current time for next frame
		auto nextLastTime = chrono::high_resolution_clock::now();

		// get time since last frame
		float deltaTime =
			chrono::duration_cast<std::chrono::microseconds>(
				chrono::high_resolution_clock::now() - lastTime)
				.count();
		// convert microseconds (weird) to seconds (less weird)
		deltaTime *= 0.000001;

		// reset lastTime so that we can calculate the deltaTime
		// on the next frame
		lastTime = nextLastTime;

		// Render scene.
		application->render(deltaTime);
		// Swap front and back buffers.
		glfwSwapBuffers(windowManager->getHandle());
		// Poll for and process events.
		glfwPollEvents();
	}

	// Quit program.
	windowManager->shutdown();
	return 0;
}
