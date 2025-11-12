/*******************************************************************
                   Carnival Target Shooter Game
********************************************************************/
#include <Duck.h>
#include "CubeMesh.h"
#include "QuadMesh.h"
#include "Vectors.h"

int vWidth = 650;  // Viewport width in pixels
int vHeight = 500; // Viewport height in pixels
glm::mat4 projection;
bool gameStarted = false;
// Lighting/shading and material properties for robot - upcoming lecture - just
// copy for now Robot RGBA material properties (NOTE: we will learn about this
// later in the semester)
GLfloat duckBody_mat_ambient[] = {0.8f, 0.8f, 0.0f, 0.2f};
GLfloat duckBody_mat_specular[] = {0.9f, 0.9f, 0.9f, 1.0f};
GLfloat duckBody_mat_diffuse[] = {0.1f, 0.1f, 0.2f, 1.0f};
GLfloat duckBody_mat_shininess[] = {80.0F};

GLfloat duckBeak_mat_ambient[] = {1.0f, 0.3f, 0.0f, 0.2f};
GLfloat duckBeak_mat_specular[] = {0.9f, 0.9f, 0.9f, 1.0f};
GLfloat duckBeak_mat_diffuse[] = {0.1f, 0.1f, 0.2f, 1.0f};
GLfloat duckBeak_mat_shininess[] = {80.0F};

GLfloat booth_mat_ambient[] = {0.1f, 0.1f, 0.1f, 1.0f};
GLfloat booth_mat_diffuse[] = {0.2f, 0.2f, 0.2f, 1.0f};
GLfloat booth_mat_specular[] = {0.0f, 0.0f, 0.0f, 1.0f};
GLfloat booth_mat_shininess[] = {0.0f};

GLfloat boothRoof_mat_ambient[] = {0.02f, 0.01f, 0.01f, 1.0f};
GLfloat boothRoof_mat_diffuse[] = {0.15f, 0.07f, 0.03f, 1.0f};
GLfloat boothRoof_mat_specular[] = {0.02f, 0.01f, 0.01f, 1.0f};
GLfloat boothRoof_mat_shininess[] = {0.0f};

GLfloat waves_mat_diffuse[] = {0.6f, 0.85f, 1.0f, 1.0f};
GLfloat waves_mat_specular[] = {0.1f, 0.2f, 0.3f, 1.0f};
GLfloat waves_mat_shininess[] = {5.0f};

// Light properties
GLfloat light_position0[] = {-4.0F, 8.0F, 8.0F, 1.0F};
GLfloat light_position1[] = {4.0F, 8.0F, 8.0F, 1.0F};
GLfloat light_diffuse[] = {1.0, 1.0, 1.0, 1.0};
GLfloat light_specular[] = {1.0, 1.0, 1.0, 1.0};
GLfloat light_ambient[] = {0.9F, 0.9F, 0.9F, 1.0F};

// Camera
float camX = 0.0f, camY = -12.0f, camZ = 16.0f;
float camZoom = 16.0f; // Initial zoom (distance from booth)
const float camZoomMin = 6.0f;
const float camZoomMax = 40.0f;
const float camMoveLimitX = 12.0f;
const float camMoveLimitY = -2.0f;
const float camMoveLimitYMin = -30.0f;
float yaw = -90.0f, pitch = 0.0f;
float lastX = 400, lastY = 300;
float speed = 2.0f;
float sensitivity = 1.0f;
int currentButton;

// Direction vector
float dirX = 0.0f, dirY = 0.0f, dirZ = -1.0f;

// Waves Dimensions
int numWaves = 6;
float wallLength = 10.0f;
float wallHeight = 2.0f;
float waveAmplitude = 1.0f;
int segments = 100;
float dx = wallLength / segments;
float frequency = numWaves * 2.0f * 3.14 / wallLength;

// Duck dimensions
float duckBodyScaleX = 1.0f, duckBodyScaleY = 0.833f * duckBodyScaleX, duckBodyScaleZ = 0.833f * duckBodyScaleX;
float duckHeadScale = 0.5f * duckBodyScaleX;
float duckBeakScaleX = 0.3f * duckHeadScale, duckBeakScaleY = 0.6f * duckHeadScale, duckBeakScaleZ = duckHeadScale;
float duckTailScaleX = 0.5f * duckBodyScaleY, duckTailScaleY = 0.5f * duckBodyScaleY, duckTailScaleZ = 0.5f * duckBodyScaleX;
float duckXPos = -6.3, duckStartingYPos = -15, duckYPos = duckStartingYPos + (wallHeight + waveAmplitude * sin(frequency * (duckXPos * 0.62)));
float spin = 0.0f; // ducks rotation along the oval path
float spinX = 0;   // ducks rotation getting knocked down horizontally
bool duckHit = false;
enum DuckPhase
{
  TOP_STRAIGHT,
  RIGHT_ARC,
  BOTTOM_STRAIGHT,
  LEFT_ARC
};
DuckPhase duckPhase = TOP_STRAIGHT;

// Booth Dimensions
float boothWidth = 16.0f;
float boothHeight = 6.0f;
float boothDepth = 4.0f;
bool hideBooth = false;

// Prototypes for functions in this module
void initOpenGL(int w, int h);
void display(void);
void reshape(int w, int h);
void mouse(int button, int state, int x, int y);
void mouseMotionHandler(int xMouse, int yMouse);
void keyboard(unsigned char key, int x, int y);

// Camera Movement functions
void updateCameraDirection();

void drawGround();
void drawBooth();
void drawWaves();

void animateDuck();

const char *vertexShaderSource = R"(
#version 330 core
layout(location = 0) in vec3 aPos;
layout(location = 1) in vec2 texCoord;
layout(location = 2) in vec3 vertexColor;

out vec2 TexCoord;
out vec3 VertexColor;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main() {
    gl_Position = projection * view * model * vec4(aPos, 1.0);
    TexCoord = texCoord;
    VertexColor = vertexColor;
}
)";

const char *fragmentShaderSource = R"(
#version 330 core
out vec4 FragColor;

in vec2 TexCoord;
in vec3 VertexColor;


uniform sampler2D ourTexture2;

void main() {
    if(TexCoord.x>=0) {
        FragColor = texture(ourTexture2, TexCoord);  
    } else {
        FragColor = vec4(VertexColor, 1.0);
    }
    // FragColor = texture(ourTexture2, TexCoord);  
    
    // FragColor = vec4(VertexColor, 1.0);  
}
)";

GLuint shaderProgram, VAO[2], VBO[2];

void compileShaders()
{
  GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
  glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
  glCompileShader(vertexShader);

  GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
  glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
  glCompileShader(fragmentShader);

  shaderProgram = glCreateProgram();
  glAttachShader(shaderProgram, vertexShader);
  glAttachShader(shaderProgram, fragmentShader);
  glLinkProgram(shaderProgram);
}

GLuint texture[3];
void setTextures()
{
  texture[0] = SOIL_load_OGL_texture(
      "src/image.png",
      SOIL_LOAD_AUTO,
      SOIL_CREATE_NEW_ID,
      SOIL_FLAG_INVERT_Y // flip Y so UVs match OpenGL coords
  );
  texture[1] = SOIL_load_OGL_texture(
      "C:\\Users\\jeelv\\Github\\Carnival-Target-Shooter-Game\\src\\image2.png",
      SOIL_LOAD_AUTO,
      SOIL_CREATE_NEW_ID,
      SOIL_FLAG_INVERT_Y // flip Y so UVs match OpenGL coords
  );
  texture[2] = SOIL_load_OGL_texture(
      "C:\\Users\\jeelv\\Github\\Carnival-Target-Shooter-Game\\src\\image3.png",
      SOIL_LOAD_AUTO,
      SOIL_CREATE_NEW_ID,
      SOIL_FLAG_INVERT_Y // flip Y so UVs match OpenGL coords
  );

  if(texture[0] == 0) {
      printf("SOIL loading error: '%s'\n", SOIL_last_result());
  }

  }

void setShaderMatrices(GLuint shaderProgram, int width, int height, glm::vec3 position)
{
  glm::mat4 model = glm::translate(glm::mat4(1.0f),position);

  glm::mat4 view = glm::lookAt(
    glm::vec3(camX, camY, camZ),
    glm::vec3(camX + dirX, camY + dirY, camZ + dirZ),
    glm::vec3(0.0f, 1.0f, 0.0f));

  glm::mat4 projection = glm::perspective(
      glm::radians(60.0f),
      (float)width / height,
      0.2f,
      140.0f);

  GLint modelLoc = glGetUniformLocation(shaderProgram, "model");
  GLint viewLoc = glGetUniformLocation(shaderProgram, "view");
  GLint projLoc = glGetUniformLocation(shaderProgram, "projection");

  glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
  glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
  glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(projection));
}

GLfloat squareVertices[] = {
    // First triangle
    -15.0f, 0.0f, -15.0f, 0.0f, 1.0f,  // back-left  __.
     15.0f, 0.0f, -15.0f, 1.0f, 1.0f,  // back-right \ |.
     15.0f, 0.0f,  15.0f, 1.0f, 0.4,  // near-right     \|.

    // Second triangle
     15.0f, 0.0f,  15.0f, 1.0f, 0.4f,  // near-right    |\  .   
    -15.0f, 0.0f,  15.0f, 0.0f, 0.4f,  // near-left     | \ .
    -15.0f, 0.0f, -15.0f, 0.0f, 1.0f,   // back-left  |__\.
};
GLfloat squareVerticesColor[] = {
    // First triangle
    -15.0f, 0.0f, -15.0f, 1.0, 0.0, 0.0,  // back-left  __.
     15.0f, 0.0f, -15.0f, 0.0, 1.0, 0.0,  // back-right \ |.
     15.0f, 0.0f,  15.0f, 0.0, 0.0, 1.0,  // near-right     \|.

     15.0f, 0.0f,  15.0f, 0.0, 0.0, 1.0,  // near-right    |\  .   
    -15.0f, 0.0f,  15.0f, 0.0, 1.0, 0.0,  // near-left     | \ .
    -15.0f, 0.0f, -15.0f, 1.0, 0.0, 0.0   // back-left  |__\.
};


void initCustomGroundMesh()
{
    // Create VBO and VAO
    glGenVertexArrays(1, &VAO[0]);
    glGenBuffers(1, &VBO[0]);

    glBindVertexArray(VAO[0]); // Bind VAO
    glBindBuffer(GL_ARRAY_BUFFER, VBO[0]); // Bind VBO
      // Upload vertex data
      glBufferData(GL_ARRAY_BUFFER, sizeof(squareVertices), squareVertices, GL_STATIC_DRAW);

      // Vertex attribute setup (#, vecs needed, type, normalized?, stride, offset)
      glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void *)0);
      glEnableVertexAttribArray(0);
      
      glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void *)(3 * sizeof(float)));
      glVertexAttrib2f(1, -0.1f, 0.0f); // Set default tex coords, will be used to disable texturing if its unchanged

      glEnableVertexAttribArray(1);

    // Unbind
    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void initCustomGroundMeshColor()
{
    glGenVertexArrays(1, &VAO[1]);
    glGenBuffers(1, &VBO[1]);

    glBindVertexArray(VAO[1]); // Bind VAO
    glBindBuffer(GL_ARRAY_BUFFER, VBO[1]); // Bind VBO
      // Upload vertex data
      glBufferData(GL_ARRAY_BUFFER, sizeof(squareVerticesColor), squareVerticesColor, GL_STATIC_DRAW);

      // Vertex attribute setup (#, vecs needed, type, normalized?, stride, offset)
      glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void *)0);
      glEnableVertexAttribArray(0);
      
      glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void *)(3 * sizeof(float)));
      glEnableVertexAttribArray(2);

    // Unbind
    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}


void drawDuckBody()
{
  glPushMatrix();
  glMaterialfv(GL_FRONT, GL_AMBIENT, duckBody_mat_ambient);
  glMaterialfv(GL_FRONT, GL_SPECULAR, duckBody_mat_specular);
  glMaterialfv(GL_FRONT, GL_DIFFUSE, duckBody_mat_diffuse);
  glMaterialfv(GL_FRONT, GL_SHININESS, duckBody_mat_shininess);
  glTranslatef(0.0f, 0.0f, 0.0f);
  glScalef(duckBodyScaleX, duckBodyScaleY, duckBodyScaleZ);
  gluSphere(gluNewQuadric(), 1.0f, 20, 20);
  glPopMatrix();
}

void drawDuckTail()
{
  glPushMatrix();
  glTranslatef(-0.6f * duckBodyScaleX, 0.2f * duckBodyScaleY, 0.0f); // relative to body
  glRotatef(-90, 0.0f, 1.0f, 0.0f);
  glRotatef(-60, 1.0f, 0.0f, 0.0f);
  glScalef(duckTailScaleX, duckTailScaleY, duckTailScaleZ);
  gluCylinder(gluNewQuadric(), 1.0f, 0.3f, 1.5, 20, 20);
  glPopMatrix();
}

void drawDuckBeak()
{
  glPushMatrix();
  glMaterialfv(GL_FRONT, GL_AMBIENT, duckBeak_mat_ambient);
  glMaterialfv(GL_FRONT, GL_SPECULAR, duckBeak_mat_specular);
  glMaterialfv(GL_FRONT, GL_DIFFUSE, duckBeak_mat_diffuse);
  glMaterialfv(GL_FRONT, GL_SHININESS, duckBeak_mat_shininess);
  glTranslatef(0.9f, 0.0f, 0.0f); // relative to head
  glRotatef(90, 0.0f, 1.0f, 0.0f);
  glScalef(duckBeakScaleX, duckBeakScaleY, duckBeakScaleZ);
  gluCylinder(gluNewQuadric(), 1.0f, 0.0f, 1.0f, 20, 20);
  glPopMatrix();
}

void drawDuckHead()
{
  glPushMatrix();
  glTranslatef(0.8f * duckBodyScaleX, 1.0f * duckBodyScaleY, 0.0f); // relative to body
  glScalef(duckHeadScale, duckHeadScale, duckHeadScale);
  gluSphere(gluNewQuadric(), 1.0f, 20, 20);
  drawDuckBeak(); // Beak nested inside head
  glPopMatrix();
}

void drawDuck()
{
  glPushMatrix();
  glTranslatef(duckXPos, duckYPos, 0);
  glRotatef(spin, 0, 0, 1.0);
  if (duckHit)
  {
    if (abs(spinX) < 90)
    {
      glRotatef(spinX, -1.0, 0, 0);
      spinX += 2;
    }
    else
    {
      spinX = 90;
      glRotatef(spinX, -1.0, 0, 0);
    }
  }
  else if (!duckHit && duckPhase == BOTTOM_STRAIGHT)
  {
    if (abs(spinX) > 0)
    {
      glRotatef(spinX, -1.0, 0, 0);
      spinX -= 2;
    }
  }
  drawDuckBody();
  drawDuckTail();
  drawDuckHead();
  glPopMatrix();
}

int main(int argc, char **argv)
{
  // Initialize GLUT
  glutInit(&argc, argv);
  glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
  glutInitWindowSize(vWidth, vHeight);
  glutInitWindowPosition(200, 30);
  glutCreateWindow("Carnival Target Shooter Game");

  initOpenGL(vWidth, vHeight);
  glewInit();
  compileShaders();
  setTextures();
  initCustomGroundMesh();
  initCustomGroundMeshColor();

  // Register callback functions
  glutKeyboardFunc(keyboard);
  glutDisplayFunc(display);
  glutReshapeFunc(reshape);
  glutMouseFunc(mouse);
  glutMotionFunc(mouseMotionHandler);

  // Start event loop, never returns
  glutMainLoop();

  return 0;
}

// Set up OpenGL. For viewport and projection setup see reshape().
void initOpenGL(int w, int h)
{
  // Set up and enable lighting
  glLightfv(GL_LIGHT0, GL_AMBIENT, light_ambient);
  glLightfv(GL_LIGHT0, GL_DIFFUSE, light_diffuse);
  glLightfv(GL_LIGHT0, GL_SPECULAR, light_specular);
  glLightfv(GL_LIGHT1, GL_AMBIENT, light_ambient);
  glLightfv(GL_LIGHT1, GL_DIFFUSE, light_diffuse);
  glLightfv(GL_LIGHT1, GL_SPECULAR, light_specular);

  glLightfv(GL_LIGHT0, GL_POSITION, light_position0);
  glLightfv(GL_LIGHT1, GL_POSITION, light_position1);

  glEnable(GL_LIGHTING);
  glEnable(GL_LIGHT0);
  glEnable(GL_LIGHT1); // This second light is currently off

  // Other OpenGL setup
  glEnable(GL_DEPTH_TEST);              // Remove hidded surfaces
  glShadeModel(GL_SMOOTH);              // Use smooth shading, makes boundaries between
                                        // polygons harder to see
  glClearColor(0.4F, 0.4F, 0.4F, 0.0F); // Color and depth for glClear
  glClearDepth(1.0f);
  glEnable(GL_NORMALIZE);                            // Renormalize normal vectors
  glHint(GL_PERSPECTIVE_CORRECTION_HINT, GL_NICEST); // Nicer perspective

  glMatrixMode(GL_MODELVIEW);
  glLoadIdentity();
}

// Callback, called whenever GLUT determines that the window should be
// redisplayed or glutPostRedisplay() has been called.
void display(void)
{
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

  glLoadIdentity();
  gluLookAt(camX, camY, camZ,
            camX + dirX, camY + dirY, camZ + dirZ,
            0.0f, 1.0f, 0.0f);

  drawDuck();
  drawBooth();
  drawGround();


  glutSwapBuffers(); // Double buffering, swap buffers
}

// Callback, called at initialization and whenever user resizes the window.
void reshape(int w, int h)
{
  // Set up viewport, projection, then change to modelview matrix mode -
  // display function will then set up camera and do modeling transforms.
  glViewport(0, 0, (GLsizei)w, (GLsizei)h);

  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();
  vWidth = w;
  vHeight = h;
  float aspect = static_cast<float>(w) / static_cast<float>(h);
  gluPerspective(60.0, aspect, 0.2, 140.0);


  glMatrixMode(GL_MODELVIEW);
  glLoadIdentity();

  // Set up the camera at position (0, 6, 22) looking at the origin, up along
  // positive y axis
  gluLookAt(0.0, 6.0, 22.0, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0);
}

void drawGround()
{
  glUseProgram(shaderProgram);
    setShaderMatrices(shaderProgram, vWidth, vHeight, glm::vec3(0.0f, -20.0f, 0.0f));
    glBindTexture(GL_TEXTURE_2D, texture[2]);
    glBindVertexArray(VAO[0]);

      glDrawArrays(GL_TRIANGLES, 0, 6);
    glBindVertexArray(0);
  glUseProgram(0);
}

void drawBoothBase()
{
  glMaterialfv(GL_FRONT, GL_AMBIENT, booth_mat_ambient);
  glMaterialfv(GL_FRONT, GL_SPECULAR, booth_mat_specular);
  glMaterialfv(GL_FRONT, GL_DIFFUSE, booth_mat_diffuse);
  glMaterialfv(GL_FRONT, GL_SHININESS, booth_mat_shininess);
  glTranslatef(0.0, -18, 0);
  glScalef(boothWidth, boothHeight, boothDepth);
  if (!hideBooth) {
    glutSolidCube(1);
  }
}

void drawBoothPillers()
{
  // Left piller
  glPushMatrix();
  glScalef(0.1, 2.5, 1);
  glTranslatef(-6.0, 0.3, 0);
  glutSolidCube(1);
  glPopMatrix();
  // Right piller
  glPushMatrix();
  glScalef(0.1, 2.5, 1);
  glTranslatef(6.0, 0.3, 0);
  glutSolidCube(1);
  glPopMatrix();
}

void drawBoothRoof()
{
  glPushMatrix();
  glMaterialfv(GL_FRONT, GL_AMBIENT, boothRoof_mat_ambient);
  glMaterialfv(GL_FRONT, GL_SPECULAR, boothRoof_mat_specular);
  glMaterialfv(GL_FRONT, GL_DIFFUSE, boothRoof_mat_diffuse);
  glMaterialfv(GL_FRONT, GL_SHININESS, boothRoof_mat_shininess);
  glScalef(1.4, 0.5, 1);
  glTranslatef(0, 4.5, 0);
  glutSolidCube(1);
  glPopMatrix();
}

void drawBooth()
{
  glPushMatrix();
  drawBoothBase();
  drawBoothPillers();
  drawBoothRoof();
  drawWaves();
  glPopMatrix();
}

void drawWaves()
{
  glTranslatef(-0.5, 0.5, 0);
  glScalef(0.1, 0.1, 1);
  glMaterialfv(GL_FRONT, GL_SPECULAR, waves_mat_specular);
  glMaterialfv(GL_FRONT, GL_DIFFUSE, waves_mat_diffuse);
  glMaterialfv(GL_FRONT, GL_SHININESS, waves_mat_shininess);
  glBegin(GL_QUADS);
  float thickness = 0.04f;
  for (int i = 0; i < segments; ++i)
  {
    float x0 = i * dx;
    float x1 = (i + 1) * dx;

    float y0 = (wallHeight + waveAmplitude * sin(frequency * x0)) + 0.5;
    float y1 = (wallHeight + waveAmplitude * sin(frequency * x1)) + 0.5;

    // Front face quad
    glVertex3f(x0, 0.0f, 0.0f);  // Bottom left
    glVertex3f(x1, 0.0f, 0.0f);  // Bottom right
    glVertex3f(x1, y1, 0.0f);    // Top right
    glVertex3f(x0, y0, 0.0f);    // Top left

    // Back face quad
    glVertex3f(x0, 0.0f, -thickness);
    glVertex3f(x1, 0.0f, -thickness);
    glVertex3f(x1, y1, -thickness);
    glVertex3f(x0, y0, -thickness);

    // Side quads (connect front and back)
    // Left side
    glVertex3f(x0, 0.0f, 0.0f);
    glVertex3f(x0, 0.0f, -thickness);
    glVertex3f(x0, y0, -thickness);
    glVertex3f(x0, y0, 0.0f);

    // Right side
    glVertex3f(x1, 0.0f, 0.0f);
    glVertex3f(x1, 0.0f, -thickness);
    glVertex3f(x1, y1, -thickness);
    glVertex3f(x1, y1, 0.0f);
  }
  glEnd();
}

// Duck's arc rotation
const float leftX = -7.5f;                         // leftmost point
const float rightX = 7.5f;                         // start arc on right
const float topY0 = duckStartingYPos + wallHeight; // raise top line
const float botY0 = duckStartingYPos - 1.0f;       // lower bottom line
const float R = 0.5f * (topY0 - botY0);            // radius

const float cy = 0.5f * (topY0 + botY0);

// Motion parameters
const float linSpeed = 0.09f;
const float freq = frequency;
const float amp = waveAmplitude;

inline float deg2rad(float d) { return d * 3.14 / 180.0f; }

float arcThetaDeg = 90.0f;

void animateDuck(int)
{
  const float angSpeedDeg = (linSpeed / R) * (180.0f / 3.14);

  switch (duckPhase)
  {
  case TOP_STRAIGHT:
  {
    duckXPos += linSpeed;
    duckYPos = topY0 + amp * sinf(freq * duckXPos * 0.66);
    spin = 0.0f;
    if (duckXPos >= rightX)
    {
      arcThetaDeg = 90.0f;
      duckPhase = RIGHT_ARC;
    }
  }
  break;

  case RIGHT_ARC:
  {
    arcThetaDeg -= angSpeedDeg;
    float th = deg2rad(arcThetaDeg);
    duckXPos = rightX + R * cosf(th);
    duckYPos = cy + R * sinf(th);
    spin = arcThetaDeg - 90.0f;
    if (arcThetaDeg <= -90.0f)
    {
      duckPhase = BOTTOM_STRAIGHT;
      duckHit = false;
    }
  }
  break;

  case BOTTOM_STRAIGHT:
  {
    duckXPos -= linSpeed;
    spin = 180.0f; // facing left
    if (duckXPos <= leftX)
    {                       // enter left arc
      arcThetaDeg = -90.0f; // start at bottom of circle
      duckPhase = LEFT_ARC;
    }
  }
  break;

  case LEFT_ARC:
  {
    arcThetaDeg -= angSpeedDeg;
    float th = deg2rad(arcThetaDeg);
    duckXPos = leftX + R * cosf(th); // left arc center
    duckYPos = cy + R * sinf(th);
    spin = arcThetaDeg - 90.0f;
    if (arcThetaDeg <= -270.0f)
    {
      duckPhase = TOP_STRAIGHT;
    }
  }
  break;
  }

  glutPostRedisplay();
  glutTimerFunc(30, animateDuck, 0);
}

// Callback, handles input from the keyboard, non-arrow keys
void keyboard(unsigned char key, int x, int y)
{
  // Normalize direction vector
  float len = sqrt(dirX * dirX + dirY * dirY + dirZ * dirZ);
  float normDirX = dirX / len;
  float normDirZ = dirZ / len;

  switch (key)
  {
  case 'r':
    if (!gameStarted)
    {
      glutTimerFunc(0, animateDuck, -1);
    }
    gameStarted = true;
    break;
  case 'h':
    hideBooth = !hideBooth;
    break;
  case 'f':
    if (duckPhase == TOP_STRAIGHT)
    {
      duckHit = true;
    }
    break;
  case 27: // ESC
    exit(0);
  }
  glutPostRedisplay(); // Trigger a window redisplay
}

// Mouse button callback - use only if you want to
void mouse(int button, int state, int x, int y)
{
  currentButton = button;
  if (button == GLUT_RIGHT_BUTTON && state == GLUT_DOWN)
  {
    lastY = y;
  }
  if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN)
  {
    lastX = x;
    lastY = y;
  }
  glutPostRedisplay();
}

// Mouse motion callback - use only if you want to
void mouseMotionHandler(int xMouse, int yMouse)
{
  if (currentButton == GLUT_RIGHT_BUTTON)
  {
    // Zoom in/out
    float dy = yMouse - lastY;
    lastY = yMouse;
    camZoom -= dy * 0.2f; // Sensitivity
    if (camZoom < camZoomMin)
      camZoom = camZoomMin;
    if (camZoom > camZoomMax)
      camZoom = camZoomMax;
    camZ = camZoom;
    glutPostRedisplay();
    return;
  }
  if (currentButton == GLUT_LEFT_BUTTON)
  {
    // Rotate camera around booth
    float dx = xMouse - lastX;
    float dy = yMouse - lastY;
    lastX = xMouse;
    lastY = yMouse;
    yaw += dx * 0.3f; // Sensitivity
    pitch -= dy * 0.3f;
    if (pitch > 40.0f)
      pitch = 40.0f;
    if (pitch < -40.0f)
      pitch = -40.0f;
    if (yaw < -125.0f)
      yaw = -125.0f;
    if (yaw > -55.0f)
      yaw = -55.0f;
    updateCameraDirection();
    glutPostRedisplay();
    return;
  }
  glutPostRedisplay();
}

void updateCameraDirection()
{
  float radYaw = yaw * 3.14 / 180.0f;
  float radPitch = pitch * 3.14 / 180.0f;

  dirX = cos(radYaw) * cos(radPitch);
  dirY = sin(radPitch);
  dirZ = sin(radYaw) * cos(radPitch);
}