#version 330 core
uniform sampler2D Texture0;
uniform int flip;
uniform int bp;

uniform vec3 MatAmb;
uniform vec3 MatDif;
uniform vec3 MatSpec;
uniform float MatShine;
uniform vec3 lightColor;
uniform vec3 lightDir;

in vec2 vTexCoord;

in vec3 fragNor;
in vec3 EPos;

out vec4 Outcolor;

void main() {

	vec4 texColor0 = texture(Texture0, vTexCoord);
	
	vec3 normal = normalize(fragNor);
	normal = (flip == 1) ? -normal : normal;
	vec3 light = normalize(-lightDir);
	
	float dC = max(dot(normal, light), 0.0);
	vec3 halfway = normalize(light + normalize(-EPos));
	float spec = pow(max(dot(halfway, normal), 0.0), MatShine);
	
	if (bp == 1){
		vec3 color = (dC + spec) * texColor0.rgb * lightColor;
		Outcolor = vec4(color, 1.0);
	}else{
		Outcolor = dC * texColor0;
	}
}

