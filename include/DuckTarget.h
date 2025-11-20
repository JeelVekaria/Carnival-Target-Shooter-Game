#include "SphereMesh.h"
#include "Shaders.h"

class DuckTarget {

public:
    enum DuckPhase {
        TOP_STRAIGHT,
        RIGHT_ARC,
        BOTTOM_STRAIGHT,
        LEFT_ARC
    };
    
    DuckTarget();

    glm::vec3 getCoords();

    bool insideDuck(glm::vec3 bullet);

    void drawDuck();
    void animateDuck();
    void hitDuck();
    void positionDuck(int position, DuckPhase phase);

private:
    SphereMesh *duckBodySphere;
    Shaders& shaders = Shaders::getInstance();

    float duckBodyScaleX, duckBodyScaleY;
    float duckHeadScale;
    float duckBeakScaleX, duckBeakScaleY;
    float duckTailScaleX, duckTailScaleY;
    float duckScaleZ;


    float duckStartingXPos, duckStartingYPos;
    float duckXPos, duckYPos;

    float spin; // ducks rotation along the oval path
    float spinX ;   // ducks rotation getting knocked down horizontally
    bool duckHit;

    // Duck's arc rotation
    float leftX;                         // leftmost point
    float rightX;                         // start arc on right
    float topY0; // raise top line
    float botY0;       // lower bottom line
    float R;            // radius

    float cy;

    // Motion parameters
    float linSpeed;
    float freq;
    float amp;

    inline float deg2rad(float d) { return d * 3.14 / 180.0f; }
    std::array<glm::vec3, 4> getHitboxCoords();

    float arcThetaDeg = 90.0f;

    Vector3 duckBody_mat_ambient;
    Vector3 duckBody_mat_specular;
    Vector3 duckBody_mat_diffuse;
    GLfloat duckBody_mat_shininess;

    Vector3 duckBeak_mat_ambient;
    Vector3 duckBeak_mat_specular;
    Vector3 duckBeak_mat_diffuse;
    GLfloat duckBeak_mat_shininess;

    DuckPhase duckPhase;

	void setMaterial(Vector3 ambient, Vector3 diffuse, Vector3 specular, GLfloat shininess);
    void drawDuckBody();
    void drawDuckTail();
    void drawDuckHead();
    void drawDuckBeak();

    
};