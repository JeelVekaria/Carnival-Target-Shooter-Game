#include "Shaders.h"
#include "SphereMesh.h"

class Bullet {
private:
    float rad2Deg(float val);
    float deg2Rad(float val);
    float bulletMaxDistance;

    float xAng;
    float yAng;
    bool bulletShot;
    float bulletMovement;

    Vector3 bullet_mat_ambient;
    Vector3 bullet_mat_diffuse;
    Vector3 bullet_mat_specular;
    GLfloat bullet_mat_shininess;
    SphereMesh *sphere;
    Shaders& shaders = Shaders::getInstance();


public:
    Bullet();
    glm::vec3 getCoords();
    void drawBullet();
    void shootBullet(float xAng, float yAng);
    void resetBullet();
    void setMaterial(Vector3 ambient, Vector3 diffuse, Vector3 specular, GLfloat shininess);
    void setTrajectory(Vector2 angles);
};