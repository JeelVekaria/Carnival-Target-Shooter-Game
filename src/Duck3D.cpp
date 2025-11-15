/*******************************************************************
                   Carnival Target Shooter Game
********************************************************************/
#include <Duck.h>
#include "CubeMesh.h"
#include "QuadMesh.h"
#include "Vectors.h"
#include "Booth.h"
#include "DuckTarget.h"
#include "Ground.h"
#include "Shaders.h"
#include "Textures.h"

int vWidth = 650;  // Viewport width in pixels
int vHeight = 500; // Viewport height in pixels
glm::mat4 projection;
bool gameStarted = false;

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

Booth *booth;
Waves *waves;
Ground *ground;
DuckTarget *duck_1;
DuckTarget *duck_2;
DuckTarget *duck_3;
DuckTarget *duck_4;
DuckTarget *duck_5;
DuckTarget *duck_6;

Shaders shaders;
Textures texture;

// Prototypes for functions in this module
void initOpenGL(int w, int h);
void display(void);
void reshape(int w, int h);
void mouse(int button, int state, int x, int y);
void mouseMotionHandler(int xMouse, int yMouse);
void keyboard(unsigned char key, int x, int y);

// Camera Movement functions
void updateCameraDirection();

void animationHandler(int);
void drawGround();


void initObjects()
{
  waves = new Waves();
  booth = new Booth();
  
  duck_1 = new DuckTarget();
  duck_1->positionDuck(0, duck_1->DuckPhase::TOP_STRAIGHT);
  duck_2 = new DuckTarget();
  duck_2->positionDuck(2, duck_2->DuckPhase::TOP_STRAIGHT);
  duck_3 = new DuckTarget();
  duck_3->positionDuck(4, duck_3->DuckPhase::TOP_STRAIGHT);
  duck_4 = new DuckTarget();
  duck_4->positionDuck(0, duck_4->DuckPhase::BOTTOM_STRAIGHT);
  duck_5 = new DuckTarget();
  duck_5->positionDuck(2, duck_5->DuckPhase::BOTTOM_STRAIGHT);
  duck_6 = new DuckTarget();
  duck_6->positionDuck(4, duck_6->DuckPhase::BOTTOM_STRAIGHT);
  
  ground = new Ground();
  ground->initializeGround();

  shaders.compileShaders();
  texture.initializeTextures();
}

int main(int argc, char **argv)
{
  // Initialize GLUT
  glutInit(&argc, argv);
  glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
  glutInitWindowSize(vWidth, vHeight);
  glutInitWindowPosition(200, 30);
  glutCreateWindow("Carnival Target Shooter Game");
  glewInit();
  initOpenGL(vWidth, vHeight);

  initObjects();
  // setTextures();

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

  duck_1->drawDuck();
  duck_2->drawDuck();
  duck_3->drawDuck();
  duck_4->drawDuck();
  duck_5->drawDuck();
  duck_6->drawDuck();
  booth->drawBooth();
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
}

void drawGround()
{
  shaders.begin();
  shaders.setShaderMatrices(vWidth, vHeight, glm::vec3(0.0f, -20.0f, 0.0f), camX, camY, camZ, dirX, dirY, dirZ);
    texture.useTexture(2);
    ground->drawGround();
  shaders.end();
}


void animationHandler(int)
{
  duck_1->animateDuck();
  duck_2->animateDuck();
  duck_3->animateDuck();
  duck_4->animateDuck();
  duck_5->animateDuck();
  duck_6->animateDuck();

  glutPostRedisplay();
  glutTimerFunc(30, animationHandler, 0);
}

// Callback, handles input from the keyboard, non-arrow keys
void keyboard(unsigned char key, int x, int y)
{
  switch (key) {
  case 'r':
    if (!gameStarted) {
      glutTimerFunc(0, animationHandler, -1);
    }
    gameStarted = true;
    break;
  case 'h':
    booth->toggleVisibility();
    break;
  case 'f':
    duck_1->hitDuck();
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
  if (button == GLUT_RIGHT_BUTTON && state == GLUT_DOWN) {
    lastY = y;
  }
  if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
    lastX = x;
    lastY = y;
  }
  glutPostRedisplay();
}

// Mouse motion callback - use only if you want to
void mouseMotionHandler(int xMouse, int yMouse)
{
  if (currentButton == GLUT_RIGHT_BUTTON) {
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
  if (currentButton == GLUT_LEFT_BUTTON) {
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

void updateCameraDirection() {
  float radYaw = yaw * 3.14 / 180.0f;
  float radPitch = pitch * 3.14 / 180.0f;

  dirX = cos(radYaw) * cos(radPitch);
  dirY = sin(radPitch);
  dirZ = sin(radYaw) * cos(radPitch);
}