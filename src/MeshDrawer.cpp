#include "MeshDrawer.h"

void drawCube(
	std::shared_ptr<MatrixStack> Model, 
	std::shared_ptr<Program> prog, 
	Mesh cube,
	glm::vec3 pos,
	int scaler, 
	int t
	){
	SetMaterial(prog, t);
	glm::vec3 scale = glm::vec3(1.0f * scaler, 0.5f, 1.0f * scaler);
	Model->pushMatrix();
	Model->translate(pos);
	Model->scale(scale);
	setModel(prog, Model);
	cube.draw_all(prog);
	Model->popMatrix();
}

void drawTower(
	std::shared_ptr<MatrixStack> Model, 
	std::shared_ptr<Program> prog, 
	Mesh tower,
	glm::vec3 pos,
	int t
	){
	SetMaterial(prog, t);
	Model->pushMatrix();
	float t_scale = tower.get_scale() * 12.0f;
	Model->pushMatrix();
	Model->rotate((float)PI/2, glm::vec3(0, 1, 0));
	Model->translate(pos);
	Model->scale(glm::vec3(t_scale));
	setModel(prog, Model);
	tower.draw_all(prog);
	Model->popMatrix();
}

void drawCommTower(
	std::shared_ptr<MatrixStack> Model, 
	std::shared_ptr<Program> prog, 
	Mesh comm,
	float sTheta
	){
	SetMaterial(prog, 6);
	
	Model->pushMatrix(); // comm towers
	glm::vec3 comm_center = comm.get_center();
	float comm_scale = comm.get_scale() * 12.0f;
	Model->translate(glm::vec3(-comm_center.x, -0.65f, -comm_center.z - 40));
	Model->rotate((float)PI, glm::vec3(0, 1, 0));
	Model->scale(glm::vec3(comm_scale));
	setModel(prog, Model);
	
	for(int i = 0; i < comm.mesh.size(); i++){
		if (i != 6 && i!= 9){comm.mesh[i]->draw(prog);}
	}
	
	Model->pushMatrix();					// animate dishes on the comm towers
	Model->translate(glm::vec3(10, 0, -10));
	Model->rotate(sTheta/4, glm::vec3(0, 1, 0));
	Model->translate(glm::vec3(-10, 0, 10));
	setModel(prog, Model);
	comm.mesh[6]->draw(prog);
	Model->popMatrix();
	
	Model->pushMatrix();
	Model->translate(glm::vec3(-10, 0, -10));
	Model->rotate(-sTheta/4, glm::vec3(0, 1, 0));
	Model->translate(glm::vec3(10, 0, 10));
	setModel(prog, Model);
	comm.mesh[9]->draw(prog);
	Model->popMatrix();
	
	Model->popMatrix(); // end comm towers
}

void drawTowers(
	std::shared_ptr<MatrixStack> Model, 
	std::shared_ptr<Program> prog, 
	Mesh tower
	){
	SetMaterial(prog, 5);
	Model->pushMatrix();
	glm::vec3 t_center = tower.get_center();
	float t_scale = tower.get_scale() * 12.0f;
	for(int i = -5; i < 6; i++){
		Model->pushMatrix();
		Model->rotate((float)PI/2, glm::vec3(0, 1, 0));
		Model->translate(glm::vec3(-t_center.x+(i*13), -1.4f, -t_center.z + 8));
		Model->scale(glm::vec3(t_scale));
		setModel(prog, Model);
		tower.draw_all(prog);
		Model->popMatrix();
	}
	for(int i = -5; i < 6; i++){
		Model->pushMatrix();
		Model->rotate(-(float)PI/2, glm::vec3(0, 1, 0));
		Model->translate(glm::vec3(-t_center.x+(i*13), -1.4f, -t_center.z + 11));
		Model->scale(glm::vec3(t_scale));
		setModel(prog, Model);
		tower.draw_all(prog);
		Model->popMatrix();
	}
	Model->popMatrix();
}

void drawSign(
	std::shared_ptr<MatrixStack> Model, 
	std::shared_ptr<Program> prog, 
	Mesh sign
	){
	SetMaterial(prog, 1);
	Model->pushMatrix();
	glm::vec3 t_center = sign.get_center();
	float t_scale = sign.get_scale() *1.25f;
	Model->rotate((float)PI/10, glm::vec3(0, 1, 1));
	Model->translate(glm::vec3(-t_center.x + 3, -1.7f, -t_center.z - 5));
	Model->scale(glm::vec3(t_scale));
	setModel(prog, Model);
	sign.draw_all(prog);
	Model->popMatrix();
}

void drawTree(std::shared_ptr<MatrixStack> Model, 
	std::shared_ptr<Program> prog, 
	Mesh trunk,
	Mesh leaf,
	bool shadow, 
	std::shared_ptr<Texture> trunk_texture,
	std::shared_ptr<Texture> leaf_texture
	){			
	if(!shadow){
		SetMaterial(prog, 5);
		trunk_texture->bind(prog->getUniform("Texture0"));
	}
	trunk.draw_all(prog);
	
	if(!shadow){
		SetMaterial(prog, 6);
		leaf_texture->bind(prog->getUniform("Texture0"));
	}
	leaf.draw_all(prog);
}

void drawTrees(std::shared_ptr<MatrixStack> Model, 
	std::shared_ptr<Program> prog, 
	Mesh trunk,
	Mesh leaf,
	bool shadow, 
	std::shared_ptr<Texture> trunk_texture,
	std::shared_ptr<Texture> leaf_texture
	){

	Model->pushMatrix();
	
	float y_ax = shadow ? -1.24f : -1.30f;
	Model->translate(glm::vec3(-trunk.get_center().x, y_ax, -trunk.get_center().z));
	float tree_scale = trunk.get_scale() * 2.0f;
	//if(shadow){ Model->scale(glm::vec3(1.0f, 0, 1.0f)); }
	
	std::vector<glm::vec3> pos;
	pos.push_back(glm::vec3(-4, 0, -4));
	pos.push_back(glm::vec3(0, 0, -8));
	pos.push_back(glm::vec3(3, 0, -7));
	pos.push_back(glm::vec3(-3, 0, 6));
	pos.push_back(glm::vec3(2, 0, 3));
	pos.push_back(glm::vec3(2, 0, -10));
	pos.push_back(glm::vec3(1, 0, -3));
	pos.push_back(glm::vec3(-2, 0, 20));
	pos.push_back(glm::vec3(-4, 0, -15));
	pos.push_back(glm::vec3(0, 0, -18));
	pos.push_back(glm::vec3(3, 0, -17));
	pos.push_back(glm::vec3(-5, 0, -45));
	pos.push_back(glm::vec3(2, 0, -30));
	
	for(int i = 0; i < pos.size(); i++){
		Model->pushMatrix();
		Model->translate(pos[i]);
		Model->rotate((float)sin(i+2), glm::vec3(0, 1, 0));
		glm::vec3 scale = (i%2 == 0) ? glm::vec3(tree_scale) : glm::vec3(tree_scale * 1.45f);
		Model->scale(scale);
		if(shadow){ Model->scale(glm::vec3(1.0f, 0, 1.0f)); }
		setModel(prog, Model);
		drawTree(Model, prog, trunk, leaf, shadow, trunk_texture, leaf_texture);
		Model->popMatrix();
	}
	Model->popMatrix();
}

void SetModel(glm::vec3 trans, float rotY, float rotX, float sc, std::shared_ptr<Program> curS) {
  		glm::mat4 Trans = glm::translate( glm::mat4(1.0f), trans);
  		glm::mat4 RotX = glm::rotate( glm::mat4(1.0f), rotX, glm::vec3(1, 0, 0));
  		glm::mat4 RotY = glm::rotate( glm::mat4(1.0f), rotY, glm::vec3(0, 1, 0));
  		glm::mat4 ScaleS = glm::scale(glm::mat4(1.0f), glm::vec3(sc));
  		glm::mat4 ctm = Trans*RotX*RotY*ScaleS;
  		glUniformMatrix4fv(curS->getUniform("M"), 1, GL_FALSE, value_ptr(ctm));
  	}

void setModel(std::shared_ptr<Program> prog, std::shared_ptr<MatrixStack>M) {
	glUniformMatrix4fv(prog->getUniform("M"), 1, GL_FALSE, value_ptr(M->topMatrix()));
}