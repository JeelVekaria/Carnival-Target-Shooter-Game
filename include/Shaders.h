class Shaders {
private:
    GLuint shaderProgram;
    glm::vec3 modelPosition;
    glm::vec3 modelRotate;
    glm::vec3 modelScale;
    float rotateAngle;

public:
    void compileShaders();
    void setShaderMatrices(int width, int height, Vector3 camera, Vector3 camDirection);

    void position(float x, float y, float z);
    void rotate(float angle, float x, float y, float z);
    void scale(float x, float y, float z);

    void begin();
    void resetTransformations();
    void end();
};
