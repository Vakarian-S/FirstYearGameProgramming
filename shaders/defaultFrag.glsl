#version 450
#extension GL_ARB_separate_shader_objects : enable

layout(location = 0) out vec4 fragColor;
layout(location = 3) in vec2 texture_coordinates;
layout(location = 4) in float isCollided;


uniform sampler2D myTexture;


void main() {
    // vec4 texture_constant = texture(myTexture, texture_coordinates);
    if (isCollided > 0.5) {
        fragColor = vec4(0.0f, 0.0f, 1.0f, 0.0f);
    } else {
        fragColor = vec4(1.0f, 0.0f, 0.0f, 0.0f);
    }
   
}