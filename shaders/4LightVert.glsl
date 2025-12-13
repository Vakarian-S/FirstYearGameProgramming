#version 450
#extension GL_ARB_separate_shader_objects : enable

layout(location = 0) in vec4 verticies_layout_location;
layout(location = 1) in vec3 normals_layout_location;
layout(location = 2) in vec2 uv_coords_layout_location;

uniform vec3 light_positions[4];
uniform mat4 modelMatrix;
uniform mat4 viewMatrix;
uniform mat4 projectionMatrix;

layout(location = 0) out vec3 vertex_normal;
layout(location = 1) out vec3 eye_direction;
layout(location = 2) out vec2 texture_coordinates;
layout(location = 3) out vec3 light_directions[4];


void main() {
    texture_coordinates = uv_coords_layout_location;
    mat3 normal_matrix = mat3(transpose(inverse(modelMatrix)));
    vertex_normal = normalize(normal_matrix * normals_layout_location); /// Rotate the normal to the correct orientation 
    vec3 vertex_position = vec3(viewMatrix * modelMatrix * verticies_layout_location);
    vec3 vertex_direction = normalize(vertex_position);
    eye_direction = -vertex_direction;
    for (int i = 0; i < 4; ++i) {
        light_directions[i] = normalize(light_positions[i] - vertex_position);
    }

    gl_Position = projectionMatrix * viewMatrix * modelMatrix * verticies_layout_location;

}
