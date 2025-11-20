#include <string>
#include <array>

#include <GL/glew.h>
#ifdef _WIN32
#include <GL/wglew.h> // For wglSwapInterval
#endif

#include <SOIL.h>
#include "Textures.h"

void Textures::initializeTextures() {

    std::array<std::string, 5> textureFiles = {
        "media/image.png",
        "media/image2.png",
        "media/image3.png",
        "media/ermAkshually.png",
        "media/despair.png",
    };
    std::array<std::string, 10> textureNumberFiles = {
        "media/number_0.png",
        "media/number_1.png",
        "media/number_2.png",
        "media/number_3.png",
        "media/number_4.png",
        "media/number_5.png",
        "media/number_6.png",
        "media/number_7.png",
        "media/number_8.png",
        "media/number_9.png",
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

    for(int i = 0; i < textureNumberFiles.size(); i++) {
        textureNumber[i] = SOIL_load_OGL_texture(
            textureNumberFiles[i].c_str(),
            SOIL_LOAD_AUTO,
            SOIL_CREATE_NEW_ID,
            SOIL_FLAG_INVERT_Y // flip Y so UVs match OpenGL coords
        );

        if(textureNumber[i] == 0) {
            printf("SOIL loading error for %s: '%s'\n", textureFiles[i], SOIL_last_result());
        }
    }
}

void Textures::useTexture(int index) {
    glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT); // T repeats to top
    glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_MIRRORED_REPEAT); // S repeats to side
    glBindTexture(GL_TEXTURE_2D, texture[index]);
}

void Textures::useTextureNumber(int index) {
    glBindTexture(GL_TEXTURE_2D, textureNumber[index]);
}
