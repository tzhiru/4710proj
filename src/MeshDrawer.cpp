#include "MeshDrawer.h"

void drawSunflower(
	std::shared_ptr<MatrixStack> Model, 
	std::shared_ptr<Program> prog, 
	glm::vec3 pos,
	Mesh stem,
	Mesh petal,
	std::shared_ptr<Texture> stem_tex,
	std::shared_ptr<Texture> petal_tex
	){
	Model->pushMatrix();
	
	SetMaterial(prog, 7);
	float scale = stem.get_scale();
	Model->scale(scale);
	Model->translate(pos);
	Model->translate(glm::vec3(0, -1.45f, 0));
	setModel(prog, Model);
	
	stem_tex->bind(prog->getUniform("Texture0"));
	stem.draw_all(prog);
	petal_tex->bind(prog->getUniform("Texture0"));
	petal.draw_all(prog);

	Model->popMatrix();
}
	
void drawRock(
	std::shared_ptr<MatrixStack> Model, 
	std::shared_ptr<Program> prog, 
	Mesh rock,
	std::shared_ptr<Texture> texture,
	glm::vec3 pos,
	float scaler,
	int rot,
	int index
	){
	SetMaterial(prog, 7);
	texture->bind(prog->getUniform("Texture0"));
	float scale = rock.get_scale() * scaler;
	Model->pushMatrix();
	Model->translate(pos);
	Model->rotate((float)PI/rot, glm::vec3(0,1,0));
	Model->scale(glm::vec3(scale));
	setModel(prog, Model);
	rock.mesh[index]->draw(prog);
	Model->popMatrix();
}

void drawTurbine(
	std::shared_ptr<MatrixStack> Model, 
	std::shared_ptr<Program> prog, 
	Mesh mesh,
	glm::vec3 pos,
	float time
	){
	SetMaterial(prog, 1);
	float scale = mesh.get_scale() * 13;
	Model->pushMatrix();
	Model->translate(pos);
	Model->scale(scale);
	Model->translate(glm::vec3(0, -3.0f, 0));
	Model->rotate((float)-PI/2, glm::vec3(0, 1, 0));
	setModel(prog, Model);
	
	mesh.mesh[4]->draw(prog);
	mesh.mesh[5]->draw(prog);
	
	Model->pushMatrix();
	glm::vec3 cen = mesh.subset_center(3, 3);
	Model->translate(cen);
	Model->rotate(time, glm::vec3(0, 0, 1));
	Model->translate(-cen);
	setModel(prog, Model);
	for(int i = 0; i <= 3; i++){
		mesh.mesh[i]->draw(prog);
	}
	Model->popMatrix();	
	
	Model->popMatrix();
}

void drawCube(
	std::shared_ptr<MatrixStack> Model, 
	std::shared_ptr<Program> prog, 
	Mesh cube,
	glm::vec3 pos,
	glm::vec3 scaler,
	int mat
	){
	SetMaterial(prog, mat);
	//glm::vec3 scale = glm::vec3(1.0f * scaler, 0.5f, 1.0f * scaler);
	Model->pushMatrix();
	Model->translate(pos);
	Model->scale(scaler);
	setModel(prog, Model);
	cube.draw_all(prog);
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
	glm::vec3 position,
	Mesh trunk,
	Mesh leaf,
	std::shared_ptr<Texture> trunk_texture,
	std::shared_ptr<Texture> leaf_texture,
	bool shadow
	){		
	
	Model->pushMatrix();
	
	float y_ax = shadow ? -1.24f : -1.30f;
	Model->translate(glm::vec3(-trunk.get_center().x, y_ax, -trunk.get_center().z));	
	Model->translate(position);
	Model->rotate((float)sin(rand() % 8), glm::vec3(0, 1, 0));
	std::vector<float> sizes = {1.0f, 1.45f, 1.65f};
	float tree_scale = trunk.get_scale() * 2.0f * sizes[rand() % 3];
	Model->scale(tree_scale);
	
	if(shadow){ Model->scale(glm::vec3(1.0f, 0, 1.0f)); }
	setModel(prog, Model);
	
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