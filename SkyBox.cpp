#include "SkyBox.h"

#include <iostream>
#include <SDL_image.h>

bool SkyBox::OnCreate()
{
    shader_ = new Shader("shaders/skyboxVert.glsl", "shaders/skyboxFrag.glsl");
    if (shader_->OnCreate() == false)
    {
        std::cout << "Skybox Shader failed ... we have a problem\n";
    }
    
    mesh_ = new Mesh("meshes/Cube.obj");
    mesh_->OnCreate();
    
    LoadCubeMap();
    return true;
}

void SkyBox::LoadCubeMap()
{
    std::vector<std::string> faces =
    {
        positive_x_file_name_,
        negative_x_file_name_,
        positive_y_file_name_,
        negative_y_file_name_,
        positive_z_file_name_,
        negative_z_file_name_,
    };
    unsigned int textureID;
    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_CUBE_MAP, textureID);
    
    for (unsigned int i = 0; i < faces.size(); i++)
    {
        if (SDL_Surface *textureSurface = IMG_Load(faces[i].c_str()))
        {
            int mode = (textureSurface->format->BytesPerPixel == 4) ? GL_RGBA : GL_RGB;
            glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i,
                         0, mode, textureSurface->w, textureSurface->h, 0, mode, GL_UNSIGNED_BYTE,
                         textureSurface->pixels
            );
            SDL_FreeSurface(textureSurface);
        }
        else
        {
            std::cout << "Cubemap tex failed to load at path: " << faces[i] << '\n';
            SDL_FreeSurface(textureSurface);
        }
    }
    
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);

    texture_id_ = textureID;
}

void SkyBox::OnDestroy()
{
    glDeleteTextures(GL_TEXTURE_CUBE_MAP, &texture_id_);
    if (shader_ != nullptr)
    {
        delete shader_;
        shader_ = nullptr;
    }

    if (mesh_ != nullptr)
    {
        delete mesh_;
        mesh_ = nullptr;
    }
}

void SkyBox::Render() const
{
    glDepthMask(GL_FALSE);
    glBindTexture(GL_TEXTURE_CUBE_MAP, texture_id_);
    mesh_->Render(GL_TRIANGLES);
    glDepthMask(GL_TRUE);
}
