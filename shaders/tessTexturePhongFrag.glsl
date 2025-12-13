#version 450
#extension GL_ARB_separate_shader_objects : enable

in vec2 uvCoordFromEval;
in vec3 normalFromEval;
in vec3 eye_direction_from_eval;
in float fog_val_from_eval;
in vec3 light_direction_from_eval;

out vec4 fragColor;
uniform sampler2D textureData;
layout (binding = 0) uniform sampler2D height_map;
layout (binding = 1) uniform sampler2D normal_map;
layout (binding = 2) uniform sampler2D diffuse_map;


void main() {
    vec4 far_deep_color = vec4(0.15, 0.15, 0.4, 0.0);
    vec4 ambient_constant = vec4(0.1, 0.0, 0.2, 0.0);

    vec4 specular_constant = vec4(1.0, 0.6, 0.3, 0.0);
    vec4 diffusion_constant = vec4(1.5, 0.2,0.0, 0.0); // This is technically wrong by being over 1, but it just looks cool

    vec3 normal_map_texture = texture(normal_map, uvCoordFromEval).xyz * 2.0 - 1.0;

    float diffusion_value = max(dot( light_direction_from_eval, normal_map_texture ), 0.0);
    vec3 reflection_vector = normalize(reflect(-light_direction_from_eval, normal_map_texture));
    float specular_value = max(dot(normalize(eye_direction_from_eval), reflection_vector), 0.0);
    specular_value = pow(specular_value, 10.0);
    vec4 diffuse_map_texture = texture(diffuse_map, uvCoordFromEval);
    vec4 final_color = (ambient_constant + (diffusion_value * diffusion_constant) + 
    (specular_constant * specular_value)) * diffuse_map_texture;


    fragColor = mix(far_deep_color, final_color, fog_val_from_eval);
}