#include <string>
#include <iostream>
#include <fstream>
#include <vector>
#include <ctime>
#include <array>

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
#include <DuckTarget.h>
#include "Waves.h"

DuckTarget::DuckTarget() {
    duckBodyScaleX = 1.0f, duckBodyScaleY = 0.833f * duckBodyScaleX, duckBodyScaleZ = 0.2f * duckBodyScaleX;
    duckHeadScale = 0.5f * duckBodyScaleX, duckHeadScaleZ = 0.2 * duckBodyScaleX;
    duckBeakScaleX = 0.3f * duckHeadScale, duckBeakScaleY = 0.6f * duckHeadScale, duckBeakScaleZ = duckHeadScale;
    duckTailScaleX = 0.2 * duckBodyScaleX, duckTailScaleY = 0.5f * duckBodyScaleY, duckTailScaleZ = 0.5f * duckBodyScaleX;

    duckStartingXPos = -6.3, duckStartingYPos = -15;
    duckXPos = duckStartingXPos;

    duckPhase = TOP_STRAIGHT;

    const float frequency = 3.768; // replacing booth->waves->getFrequency();
    const float wallHeight = 2.0f; // replacing booth->waves->getWallHeight();
    const float waveAmplitude = 1.0f; // replacing booth->waves->getWaveAmplitude();
    // If duck is starting at top half, position Y accordingly and face right
    if (duckPhase == TOP_STRAIGHT) {
        duckYPos = duckStartingYPos + (wallHeight + sin(frequency * (duckXPos * 0.62)));
        spin = 0.0f; 
    } 
    // if duck is starting at bottom half, position Y accordingly and face left
    else {
        duckYPos = duckStartingYPos - waveAmplitude ;
        spin = 180.0f; 
    }
    spinX = 0.0f;
    duckHit = false;

    // Duck's arc rotation (all constants)
    leftX = -7.5f;                         // leftmost point
    rightX = 7.5f;                         // start arc on right
    topY0 = duckStartingYPos + 2.0f; // raise top line
    botY0 = duckStartingYPos - 1.0f;       // lower bottom line
    R = 0.5f * (topY0 - botY0);            // radius
    cy = 0.5f * (topY0 + botY0);

    // Motion parameters (all constants)
    linSpeed = 0.09f;
    freq = frequency;
    amp = 1;

    float arcThetaDeg = 90.0f;

    duckBody_mat_ambient  = Vector3{0.8f, 0.8f, 0.0f};
    duckBody_mat_diffuse  = Vector3{0.9f, 0.9f, 0.9f};
    duckBody_mat_specular = Vector3{0.1f, 0.1f, 0.2f};
    duckBody_mat_shininess= {80.0F};
    
    duckBeak_mat_ambient  = Vector3{1.0f, 0.3f, 0.0f};
    duckBeak_mat_diffuse  = Vector3{0.9f, 0.9f, 0.9f};
    duckBeak_mat_specular = Vector3{0.1f, 0.1f, 0.2f};
    duckBeak_mat_shininess= {80.0F};
}

glm::vec3 DuckTarget::getCoords() {
    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(duckXPos, duckYPos, 0));
    model = glm::scale(model, glm::vec3(duckBodyScaleX, duckBodyScaleY, duckBodyScaleZ));

    glm::vec3 duckPosition(model[3]);
    return duckPosition;
}

std::array<glm::vec3,4> DuckTarget::getHitboxCoords() {
    std::array<glm::vec3,4> hitbox;
    glm::vec3 duckPosition = getCoords();
    
    // test = new QuadMesh(0.75,0.5,1);
    float xDis = 0.75;
    float yDis = 0.6;
    // 
    hitbox[0] = glm::vec3(duckPosition.x - xDis,duckPosition.y + yDis,duckPosition.z); // top left
    hitbox[1] = glm::vec3(duckPosition.x - xDis,duckPosition.y - yDis,duckPosition.z); // bottom left
    hitbox[2] = glm::vec3(duckPosition.x + xDis,duckPosition.y - yDis,duckPosition.z); // bottom right
    hitbox[3] = glm::vec3(duckPosition.x + xDis,duckPosition.y + yDis,duckPosition.z); // top right
    return hitbox;
}

bool DuckTarget::insideDuck(glm::vec3 bulletCoords) {
    std::array<glm::vec3,4> duckHitboxCoords = getHitboxCoords();

    glm::vec3 topLeft = duckHitboxCoords[0];
    glm::vec3 botLeft = duckHitboxCoords[1];
    glm::vec3 botRight = duckHitboxCoords[2];
    glm::vec3 topRight = duckHitboxCoords[3];

    if(
      bulletCoords.x > topLeft.x && bulletCoords.x > botLeft.x && bulletCoords.x < botRight.x && bulletCoords.x < topRight.x &&
      bulletCoords.y < topLeft.y && bulletCoords.y > botLeft.y && bulletCoords.y > botRight.y && bulletCoords.y < topRight.y &&
      bulletCoords.z < topLeft.z
    ) {
      return true;
    }
    return false;
}



void DuckTarget::drawDuck() {
    glPushMatrix();
        glTranslatef(duckXPos, duckYPos, 0);
        glRotatef(spin, 0, 0, 1.0);

        // if duck is hit, rotate downwards away from shooter (towards negative Z axis)
        if (duckHit) {
            if (abs(spinX) < 90) {
                glRotatef(spinX, -1.0, 0, 0);
                spinX += 12;
            } else {
                spinX = 90;
                glRotatef(spinX, -1.0, 0, 0);
            }
        } 
        // If duck is not hit and is on bottom straight, recover rotation
        else if (!duckHit && duckPhase == BOTTOM_STRAIGHT) {
            if (abs(spinX) > 0) {
                glRotatef(spinX, -1.0, 0, 0);
                spinX -= 2;
            }
        }
        drawDuckBody();
        drawDuckTail();
        drawDuckHead();
    glPopMatrix();
}

void DuckTarget::drawDuckBody() {
    setMaterial(duckBody_mat_ambient, duckBody_mat_diffuse, duckBody_mat_specular, duckBody_mat_shininess);
    glPushMatrix();
        glScalef(duckBodyScaleX, duckBodyScaleY, duckBodyScaleZ);
        gluSphere(gluNewQuadric(), 1.0f, 20, 20);
    glPopMatrix();
}

void DuckTarget::drawDuckTail() {
    setMaterial(duckBody_mat_ambient, duckBody_mat_diffuse, duckBody_mat_specular, duckBody_mat_shininess);
    glPushMatrix();
        glTranslatef(-0.6f * duckBodyScaleX, 0.2f * duckBodyScaleY, 0.0f); // relative to body
        glRotatef(-90, 0.0f, 1.0f, 0.0f);
        glRotatef(-60, 1.0f, 0.0f, 0.0f);
        glScalef(duckTailScaleX, duckTailScaleY, duckTailScaleZ);
        gluCylinder(gluNewQuadric(), 1.0f, 0.3f, 1.5, 20, 20);
    glPopMatrix();
}

void DuckTarget::drawDuckHead() {
    setMaterial(duckBody_mat_ambient, duckBody_mat_diffuse, duckBody_mat_specular, duckBody_mat_shininess);
    glPushMatrix();
        glTranslatef(0.8f * duckBodyScaleX, 1.0f * duckBodyScaleY, 0.0f); // relative to body
        glScalef(duckHeadScale, duckHeadScale, duckHeadScaleZ);
        gluSphere(gluNewQuadric(), 1.0f, 20, 20);
        drawDuckBeak(); // Beak nested inside head
    glPopMatrix();
}

void DuckTarget::drawDuckBeak() {
    setMaterial(duckBeak_mat_ambient, duckBeak_mat_diffuse, duckBeak_mat_specular, duckBeak_mat_shininess);
    glPushMatrix();
        glTranslatef(0.9f, 0.0f, 0.0f); // relative to head
        glRotatef(90, 0.0f, 1.0f, 0.0f);
        glScalef(duckBeakScaleX, duckBeakScaleY, duckBeakScaleZ);
        gluCylinder(gluNewQuadric(), 1.0f, 0.0f, 1.0f, 20, 20);
    glPopMatrix();
}

void DuckTarget::positionDuck(int position, DuckPhase phase) {
    const float boothWidth = 16.0f; // gets booth width as it determines wave length
    const float numWaves = 6.0f; // gets number of waves
    const float waveLength = boothWidth / numWaves ; // frequency calculation

    duckXPos = duckXPos + position*waveLength;
    duckPhase = phase;
    
    if (phase == BOTTOM_STRAIGHT) {
        duckYPos = duckStartingYPos - 1;
        spin = 180.0f; // facing left
        spinX = 0.0f;
    } else {
        duckYPos = duckStartingYPos + (2.0f + sinf(3.768f * (duckXPos * 0.62f)));
        spin = 0.0f; // facing right
    }
}

void DuckTarget::hitDuck()
{
    if (duckPhase == TOP_STRAIGHT) {
        duckHit = true;
    }
}

void DuckTarget::animateDuck() {
    const float angSpeedDeg = (linSpeed / R) * (180.0f / 3.14);
    float th;
    switch (duckPhase) {
    case TOP_STRAIGHT:
        duckXPos += linSpeed;
        duckYPos = topY0 + amp * sinf(freq * duckXPos * 0.66);
        spin = 0.0f;
        if (duckXPos >= rightX)
        {
            arcThetaDeg = 90.0f;
            duckPhase = RIGHT_ARC;
        }
        break;

    case RIGHT_ARC:
        arcThetaDeg -= angSpeedDeg;
        th = deg2rad(arcThetaDeg);
        duckXPos = rightX + R * cosf(th);
        duckYPos = cy + R * sinf(th);
        spin = arcThetaDeg - 90.0f;
        if (arcThetaDeg <= -90.0f)
        {
            duckPhase = BOTTOM_STRAIGHT;
            duckHit = false;
        }
        break;

    case BOTTOM_STRAIGHT:
        duckXPos -= linSpeed;
        duckYPos = duckStartingYPos - 1;
        spin = 180.0f; // facing left
        if (duckXPos <= leftX)
        {                       // enter left arc
            arcThetaDeg = -90.0f; // start at bottom of circle
            duckPhase = LEFT_ARC;
        }
        break;

    case LEFT_ARC:
        arcThetaDeg -= angSpeedDeg;
        th = deg2rad(arcThetaDeg);
        duckXPos = leftX + R * cosf(th); // left arc center
        duckYPos = cy + R * sinf(th);
        spin = arcThetaDeg - 90.0f;
        if (arcThetaDeg <= -270.0f)
        {
            duckPhase = TOP_STRAIGHT;
        }
        break;
    }
}

void DuckTarget::setMaterial(Vector3 ambient, Vector3 diffuse, Vector3 specular, GLfloat shininess){
    GLfloat duck_ambient[4] = {ambient.x, ambient.y, ambient.z, 1.0f};
    GLfloat duck_diffuse[4] = {diffuse.x, diffuse.y, diffuse.z, 1.0f};
    GLfloat duck_specular[4] = {specular.x, specular.y, specular.z, 1.0f};
    GLfloat duck_shininess[1] = {shininess};

    glMaterialfv(GL_FRONT, GL_AMBIENT, duck_ambient);
    glMaterialfv(GL_FRONT, GL_SPECULAR, duck_diffuse);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, duck_specular);
    glMaterialfv(GL_FRONT, GL_SHININESS, duck_shininess);
}
