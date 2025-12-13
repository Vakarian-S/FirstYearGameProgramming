#version 450
#extension GL_ARB_separate_shader_objects : enable

layout(location = 0) out vec4 frag_color;

layout(location = 0) in vec3 vertex_normal;
layout(location = 1) in vec3 eye_direction;
layout(location = 2) in vec2 texture_coordinates;
layout(location = 3) in vec3 light_directions[4];

uniform sampler2D myTexture;
uniform vec4 light_diffusions[4];
uniform vec4 light_speculars[4];
uniform float light_specular_intensities[4];
uniform vec4 ambient_constant;

void main() {
	vec4 texture_constant = texture(myTexture, texture_coordinates);
	vec4 colour = ambient_constant;
	
	for (int i = 0; i < 4; ++i) {
		float current_diffusion = max(dot(vertex_normal, light_directions[i]), 0.0);
		vec3 current_reflection = normalize(reflect(-light_directions[i], vertex_normal));
		float current_specular = max(dot(eye_direction, current_reflection), 0.0);
		current_specular = pow(current_specular, light_specular_intensities[i]); // Vary specular exponent for each light
		colour += (current_diffusion * light_diffusions[i]) + (current_specular * light_speculars[i]);
	}
	
	frag_color = (ambient_constant + 
	colour
	) * texture_constant;

}