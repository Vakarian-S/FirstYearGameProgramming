#version 450
#extension GL_ARB_separate_shader_objects : enable

layout(location = 0) in vec4 verticies_layout_location;
layout(location = 1) in vec3 normals_layout_location;
layout(location = 2) in vec2 uv_coords_layout_location;

uniform mat4 modelMatrix;
uniform mat4 viewMatrix;
uniform mat4 projectionMatrix;
uniform vec3 light_position;
uniform vec3 lightPos2;
uniform vec3 lightPos3;
uniform vec3 light_positions[3];


layout(location = 0) out vec3 vertex_normal;
layout(location = 1) out vec3 light_direction;
layout(location = 2) out vec3 eye_direction;
layout(location = 3) out vec2 texture_coordinates;
layout(location = 4) out vec3 light_direction_2;
layout(location = 5) out vec3 light_direction_3;



void main() {
    texture_coordinates = uv_coords_layout_location;
    mat3 normal_matrix = mat3(transpose(inverse(modelMatrix)));
    vertex_normal = normalize(normal_matrix * normals_layout_location); /// Rotate the normal to the correct orientation 
    vec3 vertex_position = vec3(viewMatrix * modelMatrix * verticies_layout_location);
    vec3 vertex_direction = normalize(vertex_position);
    eye_direction = -vertex_direction;
    light_direction = normalize(light_positions[0] - vertex_position);
    light_direction_2 = normalize(vec3(light_positions[1]) - vertex_position);
    light_direction_3 = normalize(vec3(light_positions[2]) - vertex_position);

    gl_Position = projectionMatrix * viewMatrix * modelMatrix * verticies_layout_location;

}
