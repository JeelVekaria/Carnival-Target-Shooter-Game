#include <string>
#include <array>

#include <GL/glew.h>
#ifdef _WIN32
#include <GL/wglew.h> // For wglSwapInterval
#endif

#include <SOIL.h>
#include "Textures.h"

void Textures::initializeTextures() {

    std::array<std::string, 3> textureFiles = {
        "media/image.png",
        "media/image2.png",
        "media/image3.png"
    };

    for(int i = 0; i < textureFiles.size(); i++) {
        texture[i] = SOIL_load_OGL_texture(
            textureFiles[i].c_str(),
            SOIL_LOAD_AUTO,
            SOIL_CREATE_NEW_ID,
            SOIL_FLAG_INVERT_Y // flip Y so UVs match OpenGL coords
        );

        if(texture[i] == 0) {
            printf("SOIL loading error for %s: '%s'\n", textureFiles[i], SOIL_last_result());
        }
    }
}

void Textures::useTexture(int index) {
    glBindTexture(GL_TEXTURE_2D, texture[index]);
}
