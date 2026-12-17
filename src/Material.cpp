#include "Material.h"

/* 
Reference: 
	https://people.eecs.ku.edu/~jrmiller/Courses/672/InClass/3DLighting/MaterialProperties.html
	Advanced Graphics Programming Using OpenGL, Tom McReynolds and David Blythe, Morgan Kaufmann Publishers, 2005.
*/

void SetMaterial(std::shared_ptr<Program> curS, int i) {

	switch (i) {
		case 0: // pink plasticky
			glUniform3f(curS->getUniform("MatAmb"), 0.096f, 0.046f, 0.095f);
			glUniform3f(curS->getUniform("MatDif"), 0.96f, 0.46f, 0.95f);
			glUniform3f(curS->getUniform("MatSpec"), 0.45f, 0.23f, 0.45f);
			glUniform1f(curS->getUniform("MatShine"), 120.0f);
		break;
		case 1: // chrome
			glUniform3f(curS->getUniform("MatAmb"), 0.25f, 0.25f, 0.25f);
			glUniform3f(curS->getUniform("MatDif"), 0.4f, 0.4f, 0.4f);
			glUniform3f(curS->getUniform("MatSpec"), 0.774597f, 0.774597f, 0.774597f);
			glUniform1f(curS->getUniform("MatShine"), 76.8f);
		break;
		case 2: // polished copper
			glUniform3f(curS->getUniform("MatAmb"), 0.2295f, 0.08825f, 0.0275f);
			glUniform3f(curS->getUniform("MatDif"), 0.5508f, 0.2118f, 0.066f);
			glUniform3f(curS->getUniform("MatSpec"), 0.580594f, 0.223257f, 0.0695701f);
			glUniform1f(curS->getUniform("MatShine"), 51.2f);
		break;
		case 3: // jade
			glUniform3f(curS->getUniform("MatAmb"), 0.135f, 0.2225f, 0.1575f);
			glUniform3f(curS->getUniform("MatDif"), 0.54f, 0.89f, 0.63f);
			glUniform3f(curS->getUniform("MatSpec"), 0.316228f, 0.316228f, 0.316228f);
			glUniform1f(curS->getUniform("MatShine"), 12.8f);
		break;
		case 4: // emerald
			glUniform3f(curS->getUniform("MatAmb"), 0.0215f, 0.1745f, 0.0215f);
			glUniform3f(curS->getUniform("MatDif"), 0.07568f, 0.61424f, 0.07568f);
			glUniform3f(curS->getUniform("MatSpec"), 0.633f, 0.727811f, 0.633f);
			glUniform1f(curS->getUniform("MatShine"), 76.8f);
		break;
		case 5: // brick
			glUniform3f(curS->getUniform("MatAmb"), 0.2f, 0.055f, 0.02f);
			glUniform3f(curS->getUniform("MatDif"), 0.6f, 0.2f, 0.1f);
			glUniform3f(curS->getUniform("MatSpec"), 0.05f, 0.05f, 0.05f);
			glUniform1f(curS->getUniform("MatShine"), 10.0f);
		break;
		case 6: // silver
			glUniform3f(curS->getUniform("MatAmb"), 0.19225f, 0.19225f, 0.19225f);
			glUniform3f(curS->getUniform("MatDif"), 0.50754f, 0.50754f, 0.50754f);
			glUniform3f(curS->getUniform("MatSpec"), 0.508273f, 0.508273f, 0.508273f);
			glUniform1f(curS->getUniform("MatShine"), 51.2f);
		break;
		case 7: // black plastic
			glUniform3f(curS->getUniform("MatAmb"), 0.0f, 0.0f, 0.0f);
			glUniform3f(curS->getUniform("MatDif"),  0.01f, 0.01f, 0.01f);
			glUniform3f(curS->getUniform("MatSpec"), 0.50f, 0.50f, 0.50f);
			glUniform1f(curS->getUniform("MatShine"), 32.0f);
		break;
		case 8: // pearl
			glUniform3f(curS->getUniform("MatAmb"), 0.25f, 0.21f, 0.21f);
			glUniform3f(curS->getUniform("MatDif"),  1.0f, 0.83f, 0.83f);
			glUniform3f(curS->getUniform("MatSpec"), 0.29f, 0.29f, 0.29f);
			glUniform1f(curS->getUniform("MatShine"), 11.264f);
		break;
	}
}