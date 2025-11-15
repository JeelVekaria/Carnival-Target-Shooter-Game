class QuadMesh {
    private:
    GLfloat squareVertices[180];
    GLuint VAO;
    GLuint VBO;

public:
    QuadMesh();

    void drawQuadMesh();
};