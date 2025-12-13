#version 450
#extension GL_ARB_separate_shader_objects : enable

layout(location = 0) out vec4 frag_color;

layout(location = 0) in vec3 vertex_normal;
layout(location = 1) in vec3 light_direction;
layout(location = 2) in vec3 eye_direction;
layout(location = 3) in vec2 texture_coordinates;
layout(location = 4) in vec3 light_direction_2;
layout(location = 5) in vec3 light_direction_3;
layout(location = 6) in vec3 light_directions[3];

uniform sampler2D myTexture;
uniform vec3 diffusion_constants[3];
uniform vec3 specular_constants[3];

void main() {
	vec4 specular_constant = vec4(0.3, 0.161, 0.0, 0.0);
	vec4 specular_constant_2 = vec4(0.3, 0.2, 0.4, 0.0);
	vec4 specular_constant_3 = vec4(0.5, 0.2, 0.0, 0.0);
	vec4 diffusion_constant = vec4(0.3, 0.161, 0.0, 0.0);
	vec4 diffusion_constant_2 = vec4(0.3, 0.2, 0.4, 0.0);
	vec4 diffusion_constant_3 = vec4(0.5, 0.2, 0.0, 0.0);
	vec4 ambient_constant = vec4(0.5, 0.3, 0.2, 0.0);
	vec4 texture_constant = texture(myTexture, texture_coordinates);

	float diffusion = max(dot(vertex_normal, light_direction), 0.0);
	float diffusion_2 = max(dot(vertex_normal, light_direction_2), 0.0);
	float diffusion_3 = max(dot(vertex_normal, light_direction_3), 0.0);
	
	vec3 reflection = normalize(reflect(-light_direction, vertex_normal));
	float specular = max(dot(eye_direction, reflection), 0.0);
	specular = pow(specular, 10.0);

	vec3 reflection_2 = normalize(reflect(-light_direction_2, vertex_normal));
	float specular_2 = max(dot(eye_direction, reflection_2), 0.0);
	specular_2 = pow(specular_2, 10.0);

	vec3 reflection_3 = normalize(reflect(-light_direction_3, vertex_normal));
	float specular_3 = max(dot(eye_direction, reflection_3), 0.0);
	specular_3 = pow(specular_3, 10.0);



	frag_color = (ambient_constant + 
	(diffusion * diffusion_constant) + (specular * specular_constant) +
	(diffusion_2 * diffusion_constant_2) + (specular_2 * specular_constant_2) +
	(diffusion_3 * diffusion_constant_3) + (specular_3 * specular_constant_3)
	) * texture_constant;
}