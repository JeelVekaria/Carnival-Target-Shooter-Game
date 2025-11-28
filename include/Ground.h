
class Ground {
    private:
    GLfloat squareVertices[30];
    GLuint VAO;
    GLuint VBO;
    float vertexCount;


public:
    Ground();

    void drawGround();
};