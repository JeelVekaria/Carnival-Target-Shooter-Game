class Waves
{
private:
    // void setMaterial(Vector3 ambient, Vector3 diffuse, Vector3 specular, double shininess);
    int numWaves;
    float wallLength;
    float wallHeight;
    float frequency;
    float waveAmplitude;
    int segments;
    float dx;
    
    Vector3 waves_mat_ambient;
    Vector3 waves_mat_diffuse;
    Vector3 waves_mat_specular;
    GLfloat waves_mat_shininess;
    
    void setMaterial(Vector3 ambient, Vector3 diffuse, Vector3 specular, GLfloat shininess);
    
    
    
public:

    Waves();
    Waves(int numWaves);
    void drawWaves();

    float getFrequency();
    float getWallHeight();
    float getWaveAmplitude();
};