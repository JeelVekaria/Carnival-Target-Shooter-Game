#include <string>
#include <iostream>
#include <fstream>
#include <vector>
#include <ctime>

#include <GL/glew.h>
#ifdef _WIN32
#include <GL/wglew.h> // For wglSwapInterval
#endif

#include <GL/freeglut.h>

#define GLM_FORCE_RADIANS
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtx/transform.hpp>
#include <glm/gtx/quaternion.hpp>

#include "Vectors.h"
#include "Booth.h"


void Booth::drawBoothBase()
{
    setMaterial(booth_mat_ambient, booth_mat_diffuse, booth_mat_specular, booth_mat_shininess);
    glTranslatef(0.0, -18, 0);
    glScalef(boothWidth, boothHeight, boothDepth);
    if (!hideBooth) {
        glutSolidCube(1);
    }
}

void Booth::drawBoothPillars()
{
    setMaterial(booth_mat_ambient, booth_mat_diffuse, booth_mat_specular, booth_mat_shininess);

    glPushMatrix();
        // Left pillar
        glScalef(0.1, 2.5, 1);
        glTranslatef(-6.0, 0.3, 0);
        glutSolidCube(1);
        glPopMatrix();
        // Right pillar
        glPushMatrix();
        glScalef(0.1, 2.5, 1);
        glTranslatef(6.0, 0.3, 0);
        glutSolidCube(1);
    glPopMatrix();
}

void Booth::drawBoothRoof()
{
    setMaterial(boothRoof_mat_ambient, boothRoof_mat_diffuse, boothRoof_mat_specular, boothRoof_mat_shininess);
    glPushMatrix();
        glScalef(1.4, 0.5, 1);
        glTranslatef(0, 4.5, 0);
        glutSolidCube(1);
    glPopMatrix();
}

void Booth::drawWaves()
{
    // if `Waves waves= new Waves();` it was created with new, it lives on heap instead which has slightly slower access time and needs to be deleted manually to avoid memory leaks
    // Waves *waves = new Waves(); // lives on the stack
    waves->drawWaves();
} // waves is destroyed here automatically when it lives on the stack

Booth::Booth()
{
    boothWidth = 16.0f;
    boothHeight = 6.0f;
    boothDepth = 4.0f;
    hideBooth = false;

    booth_mat_ambient = Vector3{0.1f, 0.1f, 0.1f}; 
    booth_mat_diffuse = Vector3{0.2f, 0.2f, 0.2f}; 
    booth_mat_specular = Vector3{0.0f, 0.0f, 0.0f}; 
    booth_mat_shininess = 1.0f;
    
    boothRoof_mat_ambient =  Vector3{0.02f, 0.01f, 0.01f};
    boothRoof_mat_diffuse =  Vector3{0.15f, 0.07f, 0.03f};
    boothRoof_mat_specular = Vector3{0.02f, 0.01f, 0.01f};
    boothRoof_mat_shininess = 1.0f;
    
    waves = new Waves();
}

Booth::Booth(int boothwidth,int boothheight,int boothdepth)
{
    boothWidth = this->boothWidth;
    boothHeight = this->boothHeight;
    boothDepth = this->boothDepth;
    hideBooth = false;

    booth_mat_ambient = Vector3{0.1f, 0.1f, 0.1f}; 
    booth_mat_diffuse = Vector3{0.2f, 0.2f, 0.2f}; 
    booth_mat_specular = Vector3{0.0f, 0.0f, 0.0f}; 
    booth_mat_shininess = 1.0f;
    
    boothRoof_mat_ambient =  Vector3{0.02f, 0.01f, 0.01f};
    boothRoof_mat_diffuse =  Vector3{0.15f, 0.07f, 0.03f};
    boothRoof_mat_specular = Vector3{0.02f, 0.01f, 0.01f};
    boothRoof_mat_shininess = 1.0f;
}

void Booth::drawBooth()
{
    glPushMatrix();
        drawBoothBase();
        drawBoothPillars();
        drawBoothRoof();
        drawWaves();
    glPopMatrix();

}

void Booth::toggleVisibility()
{
    hideBooth = !hideBooth;
}

void Booth::setMaterial(Vector3 ambient, Vector3 diffuse, Vector3 specular, GLfloat shininess)
{
    GLfloat booth_ambient[4] = {ambient.x, ambient.y, ambient.z, 1.0f};
    GLfloat booth_diffuse[4] = {diffuse.x, diffuse.y, diffuse.z, 1.0f};
    GLfloat booth_specular[4] = {specular.x, specular.y, specular.z, 1.0f};
    GLfloat booth_shininess[1] = {shininess};

    glMaterialfv(GL_FRONT, GL_AMBIENT, booth_ambient);
    glMaterialfv(GL_FRONT, GL_SPECULAR, booth_diffuse);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, booth_specular);
    glMaterialfv(GL_FRONT, GL_SHININESS, booth_shininess);
}
