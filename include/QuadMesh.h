#pragma once

class QuadMesh {
private:
    GLfloat squareVertices[180];
    GLuint VAO;
    GLuint VBO;

public:
    QuadMesh(float x, float y, float z);
    QuadMesh();

    void drawQuadMesh();
};