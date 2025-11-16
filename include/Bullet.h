class Bullet {
private:
    bool bulletShot;
    float rad2Deg(float val);
    float deg2Rad(float val);
    float bulletMovement;
    Vector2 bulletAngle;

    Vector3 bullet_mat_ambient;
    Vector3 bullet_mat_diffuse;
    Vector3 bullet_mat_specular;
    GLfloat bullet_mat_shininess;


public:
    Bullet();
    void drawBullet();
    void shootBullet(float xAng, float yAng);
    void resetBullet();
    void setMaterial(Vector3 ambient, Vector3 diffuse, Vector3 specular, GLfloat shininess);
};