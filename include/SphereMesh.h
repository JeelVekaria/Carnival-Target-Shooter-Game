#pragma once
class SphereMesh {
private:
    std::vector<float> vertices;

    GLuint VAO, VBO;

    float radius;
    int stacks, slices;
    glm::vec3 color;


    void populateVerticies();
    void populateVerticiesTexture();
    void addToVAO();
    void addToVAOTexture();
    void clearVerticies();

public:
    SphereMesh(/* args */);
    SphereMesh(int x);
    void drawSphereMesh();
    void setColor(float r, float g, float b);
    void setRadiusStacksSlice( float radius, int stacks, int slices);
    

};
