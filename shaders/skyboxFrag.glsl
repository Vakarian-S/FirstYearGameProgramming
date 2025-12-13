#version 450
#extension GL_ARB_separate_shader_objects : enable

layout(location = 0) out vec4 fragColor;
layout(location = 2) in vec3 texture_coordinates;

uniform samplerCube cubemap;
uniform vec4 ambient_constant;

void main() {
    fragColor = texture(cubemap, texture_coordinates) * ambient_constant;
}