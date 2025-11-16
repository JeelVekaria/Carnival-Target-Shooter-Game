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
#include "Bullet.h"

float Bullet::rad2Deg(float rad) {
  return rad * 180.0f / static_cast<float>(3.141592);
}
float Bullet::deg2Rad(float degrees) {
    return degrees * static_cast<float>(3.141592) / 180.0f;
}

Bullet::Bullet(){
    bulletShot = false;
    bulletMovement = 0.0;
    bulletAngle = Vector2(0.1, 0.1);
    bulletMaxDistance = 12;

    bullet_mat_ambient = Vector3(0.9f, 0.1f, 0.1f);
    bullet_mat_diffuse = Vector3(0.7f, 0.0f, 0.0f);
    bullet_mat_specular = Vector3(0.6f, 0.2f, 0.0f);
    bullet_mat_shininess = 0.0f;
}

glm::vec3 Bullet::getCoords() {
        glm::mat4 model = glm::mat4(1.0f);
        model = glm::translate(model, glm::vec3(0.0f, -15.0f, 7.0f));
        model = glm::rotate(model, glm::radians(bulletAngle.x), glm::vec3(0,1,0));
        model = glm::rotate(model, glm::radians(bulletAngle.y), glm::vec3(1,0,0));
        model = glm::translate(model, glm::vec3(0,0,-bulletMovement));
        // Extract translation (x,y,z) from the 4th column
        glm::vec3 bulletPos(model[3]);
        return bulletPos;
}

void Bullet::drawBullet() {
    if(bulletShot){

        setMaterial(bullet_mat_ambient, bullet_mat_diffuse, bullet_mat_specular, bullet_mat_shininess);
        
        glPushMatrix();
        // translatef is the camera position (0, -12, 20) + shift (0, -3, -13)  
        glTranslatef(0.0f, -15.0f, 7.0f);
        glRotatef(bulletAngle.x, 0.0, 1.0, 0.0);
        glRotatef(bulletAngle.y, 1.0, 0.0, 0.0);
        glTranslatef(0, 0, -bulletMovement);
        gluSphere(gluNewQuadric(), 0.3f, 20, 20);
        glPopMatrix();
        
        if(bulletShot) {
            bulletMovement += 0.4;
            if (bulletMovement > bulletMaxDistance) {
                resetBullet();
            }
        }
    }
}



void Bullet::shootBullet(float xAng, float yAng) {
    if (!bulletShot && bulletMovement<bulletMaxDistance) {
        bulletAngle.x = rad2Deg(-xAng);
        bulletAngle.y = rad2Deg(-yAng);  
        bulletShot = true;
    }
}

void Bullet::resetBullet() {
    bulletShot = false;
    bulletMovement = 0;
}

void Bullet::setMaterial(Vector3 ambient, Vector3 diffuse, Vector3 specular, GLfloat shininess) {
    GLfloat bullet_ambient[4] = {ambient.x, ambient.y, ambient.z, 1.0f};
    GLfloat bullet_diffuse[4] = {diffuse.x, diffuse.y, diffuse.z, 1.0f};
    GLfloat bullet_specular[4] = {specular.x, specular.y, specular.z, 1.0f};
    GLfloat bullet_shininess[1] = {shininess};

    glMaterialfv(GL_FRONT, GL_AMBIENT, bullet_ambient);
    glMaterialfv(GL_FRONT, GL_SPECULAR, bullet_diffuse);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, bullet_specular);
    glMaterialfv(GL_FRONT, GL_SHININESS, bullet_shininess);
}
