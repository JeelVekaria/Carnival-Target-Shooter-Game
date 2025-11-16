class Gun {
private:
    GLfloat gunVerticies[180];
    GLuint VAO;
    GLuint VBO;

public:
    Gun();
    void drawGun();
};