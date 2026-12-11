#include "Mesh.h"

void Mesh::load(
	const std::string& resourceDirectory, 
	std::string mFile
){
	std::vector<tinyobj::shape_t> TOshapes;
	std::vector<tinyobj::material_t> objMaterials;
	std::string errStr;
	bool rc = tinyobj::LoadObj(TOshapes, objMaterials, errStr, (resourceDirectory + mFile).c_str());
	if (!rc) {
		std::cerr << errStr << std::endl;
	} else {
		glm::vec3 mMin = glm::vec3((std::numeric_limits<float>::max)());
		glm::vec3 mMax = glm::vec3(-(std::numeric_limits<float>::max)());
		for (tinyobj::shape_t shapes : TOshapes){
			auto shape = std::make_shared<Shape>();
			shape->createShape(shapes);
			shape->measure();
			shape->init();
			mMin.x = MIN(mMin.x, shape->min.x);
			mMax.x = MAX(mMax.x, shape->max.x);
			mMin.y = MIN(mMin.y, shape->min.y);
			mMax.y = MAX(mMax.y, shape->max.y);
			mMin.z = MIN(mMin.z, shape->min.z);
			mMax.z = MAX(mMax.z, shape->max.z);
			mesh.push_back(shape);
		}
		
		center = Mesh::find_center(mMin, mMax);
		extent = Mesh::max_extent(mMin, mMax);
	}
}

glm::vec3 Mesh::find_center(glm::vec3 min, glm::vec3 max){
	glm::vec3 result;
	result.x = (max.x + min.x) / 2;
	result.y = (max.y + min.y) / 2;
	result.z = (max.z + min.z) / 2;
	return result;
}

glm::vec3 Mesh::subset_center(int first, int last){
	glm::vec3 min = glm::vec3((std::numeric_limits<float>::max)());
	glm::vec3 max = glm::vec3(-(std::numeric_limits<float>::max)());
	for(int i = first; i <= last; i++){
		min.x = MIN(min.x, mesh[i]->min.x);
		min.y = MIN(min.y, mesh[i]->min.y);
		min.z = MIN(min.z, mesh[i]->min.z);
		max.x = MAX(max.x, mesh[i]->max.x);
		max.y = MAX(max.y, mesh[i]->max.y);
		max.z = MAX(max.z, mesh[i]->max.z);
	}
	return find_center(min, max);
}
	
float Mesh::max_extent(glm::vec3 min, glm::vec3 max){
	return MAX((max.z - min.z), MAX((max.y - min.y), (max.x - min.x)));
}

float Mesh::get_scale(){
	return (extent != 0) ? (2.0f / extent) : 0;
}

glm::vec3 Mesh::get_center(){
	return center;
}

void Mesh::draw_all(std::shared_ptr<Program> prog){
	for (auto shape : mesh){shape->draw(prog);}
}