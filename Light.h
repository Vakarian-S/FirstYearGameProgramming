#pragma once
#include <Vector.h>

class Light
{
public:
    MATH::Vec3 light_position = MATH::Vec3(0.0f, 0.0f, 0.0f);
    MATH::Vec4 light_diffusion = MATH::Vec3(0.0f, 0.0f, 0.0f);
    MATH::Vec4 light_specular = MATH::Vec3(0.0f, 0.0f, 0.0f);
    float light_specular_intensity = 14.0f;
    
    Light();

    Light(
        const MATH::Vec3& light_position,
        const MATH::Vec4& light_diffusion,
        const MATH::Vec4& light_specular,
        const float light_specular_intensity
    ): light_position(light_position),
       light_diffusion(light_diffusion),
       light_specular(light_specular),
       light_specular_intensity(light_specular_intensity)
    {
    }

    ~Light();
};
