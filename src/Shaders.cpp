#include <string>
#include <iostream>
#include <fstream>
#include <vector>
#include <ctime>

#include <GL/glew.h>
#ifdef _WIN32
#include <GL/wglew.h> // For wglSwapInterval
#endif

#include <GL/freeglut.h>

#define GLM_FORCE_RADIANS
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtx/transform.hpp>
#include <glm/gtx/quaternion.hpp>

#include "Vectors.h"
#include "Shaders.h"

void Shaders::compileShaders() {
    const char* vertexShaderSource = R"(
        #version 330 core
        layout(location = 0) in vec3 aPos;
        layout(location = 1) in vec2 texCoord;
        layout(location = 2) in vec3 vertexColor;

        out vec2 TexCoord;
        out vec3 VertexColor;

        uniform mat4 model;
        uniform mat4 view;
        uniform mat4 projection;

        void main() {
            gl_Position = projection * view * model * vec4(aPos, 1.0);
            TexCoord = texCoord;
            VertexColor = vertexColor;
        }
    )";

    const char* fragmentShaderSource = R"(
        #version 330 core
        out vec4 FragColor;

        in vec2 TexCoord;
        in vec3 VertexColor;

        uniform sampler2D ourTexture2;

        void main() {
            if(TexCoord.x>=0) {
                FragColor = texture(ourTexture2, TexCoord);  
            } else {
                FragColor = vec4(VertexColor, 1.0);
            }
        }
    )";

    // Compile & links shaders during construction
    GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
    glCompileShader(vertexShader);
    
    GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
    glCompileShader(fragmentShader);
    
    shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);
}

void Shaders::setShaderMatrices(int width, int height, glm::vec3 position, 
                                float camX, float camY, float camZ, float dirX, float dirY, float dirZ) {
    glm::mat4 model = glm::translate(glm::mat4(1.0f),position);

    glm::mat4 view = glm::lookAt(
    glm::vec3(camX, camY, camZ),
    glm::vec3(camX + dirX, camY + dirY, camZ + dirZ),
    glm::vec3(0.0f, 1.0f, 0.0f));

    glm::mat4 projection = glm::perspective(
        glm::radians(60.0f),
        (float)width / height,
        0.2f,
        140.0f);

    GLint modelLoc = glGetUniformLocation(shaderProgram, "model");
    GLint viewLoc = glGetUniformLocation(shaderProgram, "view");
    GLint projLoc = glGetUniformLocation(shaderProgram, "projection");

    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
    glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
    glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(projection));
}

void Shaders::begin() {
    glUseProgram(shaderProgram);
}

void Shaders::end() {
    glUseProgram(0);
}
