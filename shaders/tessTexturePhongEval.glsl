#version 450
layout (triangles, equal_spacing, ccw) in;

uniform mat4 projection_matrix;
uniform mat4 view_matrix;
uniform mat4 model_matrix;
uniform vec3 light_origin;

layout(binding = 0) uniform sampler2D heightMap;
layout(binding = 1) uniform sampler2D normalMap;


in vec2 uvCoordFromCtrl[];
in vec3 normalFromCtrl[];


out vec2 uvCoordFromEval;
out vec3 normalFromEval;
out vec3 eye_direction_from_eval;
out float fog_val_from_eval;
out vec3 light_direction_from_eval;

vec2 interpolateVec2(vec2 v0, vec2 v1, vec2 v2) {
    return gl_TessCoord.x * v0 + gl_TessCoord.y * v1  + gl_TessCoord.z * v2;
}

vec3 interpolateVec3(vec3 v0, vec3 v1, vec3 v2) {
    return  gl_TessCoord.x * v0 + gl_TessCoord.y * v1 + gl_TessCoord.z * v2;
}

vec4 interpolateVec4(vec4 v0, vec4 v1, vec4 v2) {
    return  gl_TessCoord.x * v0 + gl_TessCoord.y * v1 + gl_TessCoord.z * v2;
}

const float fog_density = 0.02;
const float fog_gradient = 1.5;

void main() {
    uvCoordFromEval = interpolateVec2(uvCoordFromCtrl[0], uvCoordFromCtrl[1], uvCoordFromCtrl[2]);
    normalFromEval =  interpolateVec3(normalFromCtrl[0], normalFromCtrl[1], normalFromCtrl[2]);

    vec4 position = interpolateVec4(gl_in[0].gl_Position, gl_in[1].gl_Position, gl_in[2].gl_Position);
    vec3 vertPos = vec3(view_matrix * model_matrix * position);
    vec3 vertDir = normalize(vertPos);
    eye_direction_from_eval = -vertDir;
    light_direction_from_eval = normalize(light_origin - vertPos);
    
    float distance = length(vertPos);
    fog_val_from_eval = clamp(exp(-pow((distance*fog_density), fog_gradient)), 0.0, 1.0);
    
    /// Interpolate position across the triangle
    vec4 height = texture(heightMap,uvCoordFromEval);
    position.z =  -height.g;
    gl_Position =  projection_matrix * view_matrix * model_matrix * (position) ;
}
