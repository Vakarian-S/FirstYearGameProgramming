#version 450
#extension GL_ARB_separate_shader_objects : enable


layout(location = 0) in vec3 inVertex;
layout(location = 1) in vec3 inNormal;

layout(location = 0) uniform mat4 projection_matrix;
layout(location = 1) uniform mat4 view_matrix;
layout(location = 2) uniform mat4 model_matrix;

out vec3 reflection_normal;
out vec3 vertex_position;

uniform vec3 camera_position;

void main() {


    // If you inverse and Transpose Matrix,
    // Because the inverse and transpose removes the non orthogonal parts of a matrix
    // You only get the rotational matrix and the symmetrical scale.
    
    // The incoming Normal of the vertex is the original normal, it doesn't know the model
    // has been rotated, so. we use the transpose inverse matrix to get the model rotation
    // and multiply it to the normal so that the normal is now rotated
    mat3 rotation_matrix = mat3(transpose(inverse(model_matrix)));
    
    // As in the normal from the point of reflection.
    reflection_normal = rotation_matrix * inNormal;

    // Position of the vertex in camera space
    vertex_position = vec3(model_matrix * vec4(inVertex, 1.0));
    
    gl_Position = projection_matrix * view_matrix * model_matrix *  vec4(inVertex, 1.0);
}