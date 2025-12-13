#version 450
#extension GL_ARB_separate_shader_objects : enable

layout(location = 0) in vec4 vVertex;
layout(location = 1) in vec3 vNormal;
layout(location = 2) in vec2 uvCoord;

uniform mat4 projection_matrix;
uniform mat4 view_matrix;
uniform mat4 model_matrix;

out vec2 uvCoordFromVert;
out vec3 normalFromVert;
out vec3 eye_direction;


void main() {
    uvCoordFromVert = uvCoord;
    normalFromVert = vNormal;

    vec3 vertex_position = vec3(view_matrix * model_matrix * vVertex);
    vec3 vertex_direction = normalize(vertex_position);
    eye_direction = -vertex_direction;
    
    // vertDistance = length(viewMatrix * modelMatrix * vVertex 
    gl_Position =  vVertex;
}


