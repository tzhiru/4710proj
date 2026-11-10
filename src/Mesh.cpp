#include "Mesh.h"

void meshLoader(
	const std::string& resourceDirectory, 
	std::vector<std::shared_ptr<Shape>>& mesh, 
	std::string mFile, 
	glm::vec3& mMin, 
	glm::vec3& mMax
){
	std::vector<tinyobj::shape_t> TOshapes;
	std::vector<tinyobj::material_t> objMaterials;
	std::string errStr;
	bool rc = tinyobj::LoadObj(TOshapes, objMaterials, errStr, (resourceDirectory + mFile).c_str());
	if (!rc) {
		std::cerr << errStr << std::endl;
	} else {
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
	}
}

glm::vec3 findCenter(glm::vec3 min, glm::vec3 max){
	glm::vec3 result;
	result.x = (max.x + min.x) / 2;
	result.y = (max.y + min.y) / 2;
	result.z = (max.z + min.z) / 2;
	return result;
}
	
float maxExtent(glm::vec3 min, glm::vec3 max){
	return MAX((max.z - min.z), MAX((max.y - min.y), (max.x - min.x)));
}