#include "Waves.h"

class Booth
{
private:
    float boothWidth;
    float boothHeight;
    float boothDepth;
    
    bool hideBooth;

    Vector3 booth_mat_ambient;
    Vector3 booth_mat_diffuse;
    Vector3 booth_mat_specular;
    GLfloat booth_mat_shininess;

    Vector3 boothRoof_mat_ambient;
    Vector3 boothRoof_mat_diffuse;
    Vector3 boothRoof_mat_specular;
    GLfloat boothRoof_mat_shininess;


    void drawBoothBase();
    void drawBoothRoof();
    void drawBoothPillars();
    void drawWaves();
	void setMaterial(Vector3 ambient, Vector3 diffuse, Vector3 specular, GLfloat shininess);



public:
    Booth();
    Booth(int boothwidth, int boothheight, int boothdepth);
    Waves *waves;
    void drawBooth();
    void toggleVisibility();
};