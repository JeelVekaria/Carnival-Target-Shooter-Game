
class Ground {
    private:
    GLfloat squareVertices[30];
    GLuint VAO;
    GLuint VBO;

public:
    Ground();

    void drawGround();
};