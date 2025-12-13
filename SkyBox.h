#pragma once
#include "Mesh.h"
#include "Shader.h"

class SkyBox
{
private:
    const char *positive_x_file_name_,
               *positive_y_file_name_,
               *positive_z_file_name_,
               *negative_x_file_name_,
               *negative_y_file_name_,
               *negative_z_file_name_;
    Shader* shader_;
    Mesh* mesh_;
    Vec4 ambient_ = Vec4(1.0f, 1.0f, 1.0f, 0.0f);
    unsigned int texture_id_;

public:
    SkyBox(
        const char* positive_x_file_name,
        const char* positive_y_file_name,
        const char* positive_z_file_name,
        const char* negative_x_file_name,
        const char* negative_y_file_name,
        const char* negative_z_file_name
    ): positive_x_file_name_(positive_x_file_name),
       positive_y_file_name_(positive_y_file_name),
       positive_z_file_name_(positive_z_file_name),
       negative_x_file_name_(negative_x_file_name),
       negative_y_file_name_(negative_y_file_name),
       negative_z_file_name_(negative_z_file_name),
       shader_(nullptr),
       mesh_(nullptr),
       texture_id_(NAN)
    {
    }

    ~SkyBox() = default;


    bool OnCreate();
    void LoadCubeMap();
    void OnDestroy();
    Shader* GetShader() const { return shader_; }
    void Render() const;

    void SetAmbient(const Vec4& ambient) { ambient_ = ambient; }
    Vec4 GetAmbient() const { return ambient_; }
    unsigned int GetTextureID() const { return texture_id_; }
};
