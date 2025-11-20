class Textures {
private:
    GLuint texture[10];
    GLuint textureNumber[10];

public:
    void initializeTextures();
    void useTexture(int index);
    void useTextureNumber(int index);
};
