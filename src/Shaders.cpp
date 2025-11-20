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

float Shaders::deg2rad(float degree) {
    return degree * 3.141592 / 180.0;
}

void Shaders::compileShaders()
{
    modelPosition = glm::vec3(0.0f, 0.0f, 0.0f);
    modelRotate = glm::vec3(1.0f, 1.0f, 1.0f);
    modelScale = glm::vec3(1.0f, 1.0f, 1.0f);
    rotateAngle = 0.0f;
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
        uniform bool stickToCamera;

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

    // Same steps as above but for bullseye shader
    const char* vertexShaderSourceBullseye = R"(
        #version 330 core
        layout(location = 0) in vec3 aPos;
        layout(location = 2) in vec3 vertexColor;

        out vec3 VertexColor;
        out vec4 pixelPosition;

        uniform mat4 model;
        uniform mat4 view;
        uniform mat4 projection;

        void main() {
            gl_Position = projection * view * model * vec4(aPos, 1.0);
            VertexColor = vertexColor;
            pixelPosition = vec4(aPos, 1.0);
        }
    )";

    const char* fragmentShaderSourceBullseye = R"(
        #version 330 core
        out vec4 FragColor;

        in vec3 VertexColor;
        in vec4 pixelPosition;

        void main() {
            if(pixelPosition.z>0.95 || (pixelPosition.z<0.84 && pixelPosition.z>0.62)) {
                FragColor = vec4(1.0, 0.0, 0.0, 1.0);
            } else {
                FragColor = vec4(VertexColor, 1.0);
             }
        }
    )";

    vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertexShaderSourceBullseye, NULL);
    glCompileShader(vertexShader);
    
    fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentShaderSourceBullseye, NULL);
    glCompileShader(fragmentShader);
    
    shaderProgramBullseye = glCreateProgram();
    glAttachShader(shaderProgramBullseye, vertexShader);
    glAttachShader(shaderProgramBullseye, fragmentShader);
    glLinkProgram(shaderProgramBullseye);
}

void Shaders::setShaderMatrices(int width, int height, Vector3 camera, Vector3 camDirection) {
    this->width=width;
    this->height=height;
    this->camera=camera;
    this->camDirection=camDirection;

    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, modelPosition);
    model = glm::rotate(model, rotateAngle, modelRotate);
    if (twoRotations){
        model = glm::rotate(model, rotateAngle2, modelRotate2);
    }
    model = glm::scale(model, modelScale);
    
    glm::mat4 view = glm::lookAt(
        glm::vec3(camera.x, camera.y, camera.z),
        glm::vec3(camera.x + camDirection.x, camera.y + camDirection.y, camera.z + camDirection.z),
        glm::vec3(0.0f, 1.0f, 0.0f)
    );
    
    glm::mat4 projection = glm::perspective(
        glm::radians(60.0f),
        (float)width / height,
        0.2f,
        140.0f
    );
    
    GLint modelLoc = glGetUniformLocation(shaderProgram, "model");
    GLint viewLoc = glGetUniformLocation(shaderProgram, "view");
    GLint projLoc = glGetUniformLocation(shaderProgram, "projection");
    GLint stickLoc = glGetUniformLocation(shaderProgram, "stickToCamera");
    
    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
    glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
    glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(projection));
    glUniform1i(stickLoc, false);
    twoRotations = false;
}

void Shaders::position(float x, float y, float z) {
    modelPosition = glm::vec3(x,y,z);
}

void Shaders::rotate(float angle, float x, float y, float z) {
    rotateAngle = angle;
    modelRotate = glm::vec3(x, y, z);
}
void Shaders::rotate2(  float angle1,  float x1, float y1, float z1,
                        float angle2,  float x2, float y2, float z2) {
    twoRotations = true;
    rotateAngle = angle1;
    modelRotate = glm::vec3(x1, y1, z1);
    rotateAngle2 = angle2;
    modelRotate2 = glm::vec3(x2, y2, z2);

}

void Shaders::scale(float x, float y, float z) {
    modelScale = glm::vec3(x,y,z);
}

void Shaders::begin() {
    glUseProgram(shaderProgram);
    setShaderMatrices(width, height, camera, camDirection);
}

void Shaders::beginBullseyeRelative(float spinAngle, float spinArcAngle, glm::vec3 pivotPoint, bool displayTargetRings) {
    glUseProgram(shaderProgramBullseye);
    setShaderMatrices2(width, height, camera, camDirection, deg2rad(spinAngle), deg2rad(spinArcAngle), pivotPoint, displayTargetRings);
}

void Shaders::beginGunRelative() {
    glUseProgram(shaderProgram);
    setShaderMatricesGun();
}

void Shaders::setShaderMatricesGun() {
    glm::mat4 model = glm::mat4(1.0f);
    glm::vec3 pivotPoint(0,-12,21);

    model = glm::translate(model, pivotPoint);
        model = glm::rotate(model, rotateAngle, modelRotate);
        model = glm::rotate(model, rotateAngle2, modelRotate2);
    model = glm::translate(model, -pivotPoint);

    model = glm::translate(model, modelPosition);
    model = glm::scale(model, modelScale);
    
    glm::mat4 view = glm::lookAt(
        glm::vec3(camera.x, camera.y, camera.z),
        glm::vec3(camera.x + camDirection.x, camera.y + camDirection.y, camera.z + camDirection.z),
        glm::vec3(0.0f, 1.0f, 0.0f)
    );
    
    glm::mat4 projection = glm::perspective(
        glm::radians(60.0f),
        (float)width / height,
        0.2f,
        140.0f
    );

    GLint modelLoc = glGetUniformLocation(shaderProgram, "model");
    GLint viewLoc = glGetUniformLocation(shaderProgram, "view");
    GLint projLoc = glGetUniformLocation(shaderProgram, "projection");
    GLint stickLoc = glGetUniformLocation(shaderProgram, "stickToCamera");
    
    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
    glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
    glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(projection));
    glUniform1i(stickLoc, false);
    twoRotations = false;
}

void Shaders::setShaderMatrices2(int width, int height, Vector3 camera, Vector3 camDirection, float spinAngle, float spinArcAngle, glm::vec3 pivotPoint, bool displayTargetRings) {
    glm::mat4 model = glm::mat4(1.0f);
    
    model = glm::translate(model, pivotPoint);
        model = glm::rotate(model, -spinAngle, glm::vec3(1,0,0)); // sets falling angle
        model = glm::rotate(model, spinArcAngle, glm::vec3(0,0,1)); // rotate angle around arcs
    model = glm::translate(model, -pivotPoint);

    model = glm::translate(model, modelPosition);
    model = glm::rotate(model, rotateAngle, modelRotate);
    model = glm::scale(model, modelScale);
    
    glm::mat4 view = glm::lookAt(
        glm::vec3(camera.x, camera.y, camera.z),
        glm::vec3(camera.x + camDirection.x, camera.y + camDirection.y, camera.z + camDirection.z),
        glm::vec3(0.0f, 1.0f, 0.0f)
    );
    
    glm::mat4 projection = glm::perspective(
        glm::radians(60.0f),
        (float)width / height,
        0.2f,
        140.0f
    );

    GLint modelLoc;
    GLint viewLoc;
    GLint projLoc;
    if (displayTargetRings) {
        modelLoc = glGetUniformLocation(shaderProgramBullseye, "model");
        viewLoc  = glGetUniformLocation(shaderProgramBullseye, "view");
        projLoc  = glGetUniformLocation(shaderProgramBullseye, "projection");
    } else {
        glUseProgram(shaderProgram);
        modelLoc = glGetUniformLocation(shaderProgram, "model");
        viewLoc  = glGetUniformLocation(shaderProgram, "view");
        projLoc  = glGetUniformLocation(shaderProgram, "projection");
    }

    
    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
    glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
    glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(projection));

    twoRotations = false;
}


void Shaders::resetTransformations() {
    modelPosition = glm::vec3(0.0f, 0.0f, 0.0f);
    modelRotate = glm::vec3(1.0f, 1.0f, 1.0f);
    modelScale = glm::vec3(1.0f, 1.0f, 1.0f);
    rotateAngle = 0.0f;
}

void Shaders::end() {
    glUseProgram(0);
    resetTransformations();
}
