#include "DrawMesh.h"

void drawBunnies(
	std::shared_ptr<MatrixStack> Model, 
	std::shared_ptr<Program> prog, 
	std::shared_ptr<Shape> theBunny, 
	bool shadow
	){
	int material = 3; // m_toggle ? 4 : 3;
	if(!shadow){ SetMaterial(prog, material); }
	Model->pushMatrix();
	float sp = 3.0;
	float off = -3.5;
	float y_ax = shadow ? -1.23f : -1.35f;
	for (int i = 0; i < 3; i++) {
		for (int j =0; j < 3; j++) {
			Model->pushMatrix();
			Model->translate(glm::vec3(off + sp * i, y_ax, off + sp * j));
			Model->rotate((float)(PI/4)*i+j, glm::vec3(0, 1, 0));
			Model->scale(glm::vec3(4, 4, 4));
			if(shadow){ Model->scale(glm::vec3(1.0f, 0, 1.0f)); }
			setModel(prog, Model);
			theBunny->draw(prog);
			Model->popMatrix();
		}
	}
	Model->popMatrix();
}

void drawCommTower(
	std::shared_ptr<MatrixStack> Model, 
	std::shared_ptr<Program> prog, 
	std::vector<std::shared_ptr<Shape>> comm,
	glm::vec3 commMin, glm::vec3 commMax,
	float sTheta
	){
	SetMaterial(prog, 6);
	
	Model->pushMatrix(); // comm towers
	glm::vec3 comm_center = findCenter(commMin, commMax);
	float comm_scale = (2.0f / maxExtent(commMin, commMax))*12;
	Model->translate(glm::vec3(-comm_center.x, -0.65f, -comm_center.z - 40));
	Model->rotate((float)PI, glm::vec3(0, 1, 0));
	Model->scale(glm::vec3(comm_scale));
	setModel(prog, Model);
	
	for(int i = 0; i < comm.size(); i++){
		if (i != 6 && i!= 9){comm[i]->draw(prog);}
	}
	
	Model->pushMatrix();					// animate dishes on the comm towers
	Model->translate(glm::vec3(10, 0, -10));
	Model->rotate(sTheta/4, glm::vec3(0, 1, 0));
	Model->translate(glm::vec3(-10, 0, 10));
	setModel(prog, Model);
	comm[6]->draw(prog);
	Model->popMatrix();
	
	Model->pushMatrix();
	Model->translate(glm::vec3(-10, 0, -10));
	Model->rotate(-sTheta/4, glm::vec3(0, 1, 0));
	Model->translate(glm::vec3(10, 0, 10));
	setModel(prog, Model);
	comm[9]->draw(prog);
	Model->popMatrix();
	
	Model->popMatrix(); // end comm towers
}

void drawTower(
	std::shared_ptr<MatrixStack> Model, 
	std::shared_ptr<Program> prog, 
	std::vector<std::shared_ptr<Shape>> tower,
	glm::vec3 towerMin, glm::vec3 towerMax
	){
	SetMaterial(prog, 5);
	Model->pushMatrix();
	glm::vec3 t_center = findCenter(towerMin, towerMax);
	float t_scale = (2.0f / maxExtent(towerMin, towerMax))*12;
	for(int i = -6; i < 6; i++){
		Model->pushMatrix();
		Model->rotate((float)PI/2, glm::vec3(0, 1, 0));
		Model->translate(glm::vec3(-t_center.x+(i*13), -1.4f, -t_center.z + 8));
		Model->scale(glm::vec3(t_scale));
		setModel(prog, Model);
		for (auto shape : tower){shape->draw(prog);}
		Model->popMatrix();
	}
	for(int i = -5; i < 7; i++){
		Model->pushMatrix();
		Model->rotate(-(float)PI/2, glm::vec3(0, 1, 0));
		Model->translate(glm::vec3(-t_center.x+(i*13), -1.4f, -t_center.z + 11));
		Model->scale(glm::vec3(t_scale));
		setModel(prog, Model);
		for (auto shape : tower){shape->draw(prog);}
		Model->popMatrix();
	}
	Model->popMatrix();
}

void drawSign(
	std::shared_ptr<MatrixStack> Model, 
	std::shared_ptr<Program> prog, 
	std::vector<std::shared_ptr<Shape>> sign,
	glm::vec3 signMin, glm::vec3 signMax
	){
	SetMaterial(prog, 1);
	Model->pushMatrix();
	glm::vec3 t_center = findCenter(signMin, signMax);
	float t_scale = (2.0f / maxExtent(signMin, signMax))*1.25f;
	Model->rotate((float)PI/10, glm::vec3(0, 1, 1));
	Model->translate(glm::vec3(-t_center.x + 3, -1.7f, -t_center.z - 5));
	Model->scale(glm::vec3(t_scale));
	setModel(prog, Model);
	for (auto shape : sign){shape->draw(prog);}
	Model->popMatrix();
}
	
void drawTrees(
	std::shared_ptr<MatrixStack> Model, 
	std::shared_ptr<Program> prog, 
	std::vector<std::shared_ptr<Shape>> tree, 
	bool shadow,
	glm::vec3 treeMin, glm::vec3 treeMax
	){
	int material = 4; // m_toggle ? 3 : 4;
	if(!shadow){ SetMaterial(prog, material); }
	Model->pushMatrix();
	glm::vec3 t_center = findCenter(treeMin, treeMax);
	float tree_scale = (2.0f / maxExtent(treeMin, treeMax)) * 2.0f;
	float y_ax = shadow ? -1.24f : -1.30f;
	Model->translate(glm::vec3(-t_center.x, y_ax, -t_center.z));
	std::vector<glm::vec3> pos;
	pos.push_back(glm::vec3(-4, 0, -4));
	pos.push_back(glm::vec3(0, 0, -8));
	pos.push_back(glm::vec3(3, 0, -7));
	pos.push_back(glm::vec3(-3, 0, 6));
	pos.push_back(glm::vec3(2, 0, 3));
	pos.push_back(glm::vec3(2, 0, -10));
	pos.push_back(glm::vec3(1, 0, -3));
	pos.push_back(glm::vec3(-2, 0, 20));
	for(int i = 0; i < pos.size(); i++){
		Model->pushMatrix();
		Model->translate(pos[i]);
		Model->rotate((float)sin(i+2), glm::vec3(0, 1, 0));
		glm::vec3 scale = (i%2 == 0) ? glm::vec3(tree_scale) : glm::vec3(tree_scale * 1.45f);
		Model->scale(scale);
		if(shadow){ Model->scale(glm::vec3(1.0f, 0, 1.0f)); }
		setModel(prog, Model);
		for (auto shape : tree){shape->draw(prog);}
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