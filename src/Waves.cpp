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
#include "Waves.h"

Waves::Waves()
{
    numWaves = 6;
    wallLength = 10.0f;
    wallHeight = 2.0f;
    waveAmplitude = 1.0f;
    segments = 100;
    dx = wallLength / segments;
    frequency = numWaves * 2.0f * 3.14f / wallLength;

    waves_mat_ambient = Vector3(0.1f, 0.3f, 0.4f);
    waves_mat_diffuse = Vector3(0.0f, 0.0f, 0.8f);
    waves_mat_specular = Vector3(0.0f, 0.2f, 0.2f);
    waves_mat_shininess = 0.0f;
}

Waves::Waves(int numWaves)
{
    this->numWaves = numWaves;
    wallLength = 10.0f;
    wallHeight = 2.0f;
    waveAmplitude = 1.0f;
    segments = 100;
    dx = wallLength / segments;
    frequency = numWaves * 2.0f * 3.14f / wallLength;

    waves_mat_ambient = Vector3(0.1f, 0.3f, 0.4f);
    waves_mat_diffuse = Vector3(0.0f, 0.0f, 0.8f);
    waves_mat_specular = Vector3(0.0f, 0.2f, 0.2f);
    waves_mat_shininess = 0.0f;
}



void Waves::drawWaves()
{
    setMaterial(waves_mat_ambient, waves_mat_diffuse, waves_mat_specular, waves_mat_shininess);
    
    glTranslatef(-0.5, 0.5, 0);
    glScalef(0.1, 0.1, 1);
    glBegin(GL_QUADS);
    float thickness = 0.04f;
    for (int i = 0; i < segments; ++i) {
        float x0 = i * dx;
        float x1 = (i + 1) * dx;

        float y0 = (wallHeight + waveAmplitude * sin(frequency * x0)) + 0.5;
        float y1 = (wallHeight + waveAmplitude * sin(frequency * x1)) + 0.5;

        // Front face quad
        glVertex3f(x0, 0.0f, 0.0f);  // Bottom left
        glVertex3f(x1, 0.0f, 0.0f);  // Bottom right
        glVertex3f(x1, y1, 0.0f);    // Top right
        glVertex3f(x0, y0, 0.0f);    // Top left

        // Back face quad
        glVertex3f(x0, 0.0f, -thickness);
        glVertex3f(x1, 0.0f, -thickness);
        glVertex3f(x1, y1, -thickness);
        glVertex3f(x0, y0, -thickness);

        // Side quads (connect front and back)
        // Left side
        glVertex3f(x0, 0.0f, 0.0f);
        glVertex3f(x0, 0.0f, -thickness);
        glVertex3f(x0, y0, -thickness);
        glVertex3f(x0, y0, 0.0f);

        // Right side
        glVertex3f(x1, 0.0f, 0.0f);
        glVertex3f(x1, 0.0f, -thickness);
        glVertex3f(x1, y1, -thickness);
        glVertex3f(x1, y1, 0.0f);
  }
  glEnd();
}

float Waves::getFrequency(){
    return frequency;
}
float Waves::getWallHeight(){
    return wallHeight;
}
float Waves::getWaveAmplitude(){
    return waveAmplitude;
}

void Waves::setMaterial(Vector3 ambient, Vector3 diffuse, Vector3 specular, GLfloat shininess)
{
    GLfloat waves_ambient[4] = {ambient.x, ambient.y, ambient.z, 1.0f};
    GLfloat waves_diffuse[4] = {diffuse.x, diffuse.y, diffuse.z, 1.0f};
    GLfloat waves_specular[4] = {specular.x, specular.y, specular.z, 1.0f};
    GLfloat waves_shininess[1] = {shininess};

    glMaterialfv(GL_FRONT, GL_AMBIENT, waves_ambient);
    glMaterialfv(GL_FRONT, GL_SPECULAR, waves_diffuse);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, waves_specular);
    glMaterialfv(GL_FRONT, GL_SHININESS, waves_shininess);
}
