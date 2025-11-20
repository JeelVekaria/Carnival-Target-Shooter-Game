#pragma once

class Shaders {
private:
    GLuint shaderProgram;
    GLuint shaderProgramBullseye;
    glm::vec3 modelPosition;
    glm::vec3 modelRotate;
    glm::vec3 modelScale;
    float rotateAngle;
    bool twoRotations;
    float rotateAngle2;
    glm::vec3 modelRotate2;

    int width;
    int height;
    Vector3 camera;
    Vector3 camDirection;
    float deg2rad(float degree);
    
    
    
public:
    static Shaders& getInstance() {
        static Shaders instance;
        return instance;
    };
    void compileShaders();
    void setShaderMatrices(int width, int height, Vector3 camera, Vector3 camDirection);
    void setShaderMatrices2(int width, int height, Vector3 camera, Vector3 camDirection, float spinAngle, float spinArcAngle, glm::vec3 pivotPoint, bool displayTargetRings);

    void position(float x, float y, float z);
    void rotate(float angle, float x, float y, float z);
    void rotate2(float angle1, float x1, float y1, float z1, float angle2, float x2, float y2, float z2);
    void scale(float x, float y, float z);

    void begin();
    void beginBullseyeRelative(float spinAngle, float spinArcAngle, glm::vec3 pivotPoint, bool displayTargetRings);

    void beginGunRelative();
    void setShaderMatricesGun();

    void resetTransformations();
    void end();
};
