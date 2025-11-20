#include "QuadMesh.h"
#include "Shaders.h"

class Gun {
private:
    GLfloat gunVerticies[180];
    GLuint VAO;
    GLuint VBO;
    Shaders& shaders = Shaders::getInstance();
    QuadMesh *quad;

    void drawGunBarrel();
public:
    Gun();

    void drawGun();
};