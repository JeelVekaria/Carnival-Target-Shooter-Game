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
    sphere = new SphereMesh();
    sphere->setColor(0.8,0,0.4);
    bulletShot = false;
    bulletMovement = 0.0;
    bulletMaxDistance = 14;
    bullet_mat_ambient = Vector3(0.9f, 0.1f, 0.1f);
    bullet_mat_diffuse = Vector3(0.7f, 0.0f, 0.0f);
    bullet_mat_specular = Vector3(0.6f, 0.2f, 0.0f);
    bullet_mat_shininess = 0.0f;
}

glm::vec3 Bullet::getCoords() {
        glm::mat4 model = glm::mat4(1.0f);
        glm::vec3 pivotPoint(0,-12,21);

        // pivot point
        model = glm::translate(model, pivotPoint);
            model = glm::rotate(model, -xAng, glm::vec3(0,1,0));
            model = glm::rotate(model, -yAng, glm::vec3(1,0,0));
        model = glm::translate(model, -pivotPoint);

        model = glm::translate(model, glm::vec3(0.0f, -15.0f, 10.0f));
        model = glm::translate(model, glm::vec3(0,0,-bulletMovement));
        // Extract translation (x,y,z) from the 4th column
        glm::vec3 bulletPos(model[3]);
        return bulletPos;
}

void Bullet::drawBullet() {
    Vector3 camera(0.0f, -12.0f, 20.0f);
    shaders.scale(0.4,0.4,0.4);
    shaders.position(0,camera.y-3,camera.z-bulletMovement-10);
    shaders.rotate2(-xAng, 0.0, 1.0, 0.0,
                    -yAng, 1.0, 0.0, 0.0);

    shaders.beginGunRelative();
        sphere->drawSphereMesh();
    shaders.end();

        if(bulletShot) {
            bulletMovement += 0.4;
            if (bulletMovement > bulletMaxDistance) {
                resetBullet();
            }
        }
}

void Bullet::shootBullet(float xAng, float yAng) {
    if (!bulletShot && bulletMovement<bulletMaxDistance) {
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

void Bullet::setTrajectory(Vector2 angles) {
    if (!bulletShot && bulletMovement<bulletMaxDistance) {
        xAng = angles.x;
        yAng = angles.y;
    }
}
