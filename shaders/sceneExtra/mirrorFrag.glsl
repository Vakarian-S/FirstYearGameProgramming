#version 450
#extension GL_ARB_separate_shader_objects: enable

layout (location = 0) out vec4 fragColor;

in vec3 reflection_normal;
in vec3 vertex_position;

uniform samplerCube skybox;
uniform vec3 camera_position;
uniform vec4 ambient_constant;

void main() {
    float refraction_ratio = 1.00 / 1.52f;
    vec3 view_direction_vector = normalize(vertex_position - camera_position);

    // For a given incident vector I and surface normal N reflect returns the reflection direction
    // calculated as I - 2.0 * dot(N, I) * N.
    vec3 reflection_direction_vector = reflect(
        view_direction_vector,
        normalize(reflection_normal)
    );

    vec3 refraction_direction_vector = refract(
        view_direction_vector,
        normalize(reflection_normal),
        refraction_ratio
    );

    vec4 reflection_color = texture(skybox, reflection_direction_vector);
    vec4 refraction_color = texture(skybox, refraction_direction_vector);

    float dot_angle = dot(-view_direction_vector, reflection_normal);


    // vec3 finalColor = mix(refractedColor, reflectedColor,cosTheta);
    vec4 mixed_color = mix(
        reflection_color,
        refraction_color,
        dot_angle
    );
    ;
    vec4 ambieambient_constant_to_use = ambient_constant;
    // If value does not come it is equal to 0.0 0.0 0.0
    if (
    ambient_constant.x < 0.001f &&
    ambient_constant.y < 0.001f &&
    ambient_constant.z < 0.001f
    ) {
        ambieambient_constant_to_use = vec4(1.0, 1.0, 1.0, 1.0);
    }
    fragColor = ambieambient_constant_to_use * vec4(mixed_color.rgb, 1.0);

}
