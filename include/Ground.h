
class Ground {
    private:
    GLfloat squareVertices[30];
    GLuint VAO;
    GLuint VBO;

public:
    Ground();
    Ground(float size);

    void initializeGround();
    void drawGround();
};