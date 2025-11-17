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

public:
    void compileShaders();
    void setShaderMatrices(int width, int height, Vector3 camera, Vector3 camDirection);

    void setShaderMatricesBullseye(int width, int height, Vector3 camera, Vector3 camDirection);

    void position(float x, float y, float z);
    void rotate(float angle, float x, float y, float z);
    void rotate2(float angle1, float x1, float y1, float z1, float angle2, float x2, float y2, float z2);
    void scale(float x, float y, float z);

    void begin();
    void beginBullseye();
    
    void resetTransformations();
    void end();
};
