class Shaders {
private:
    GLuint shaderProgram;
    
public:
    void compileShaders();
    void setShaderMatrices(int width, int height, glm::vec3 position, 
                            float camX, float camY, float camZ, float dirX, float dirY, float dirZ);
    void begin();
    void end();
};
