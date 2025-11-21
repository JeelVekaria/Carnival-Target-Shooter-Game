/*******************************************************************
                   Carnival Target Shooter Game
********************************************************************/
#include <CarnivalGame.h>
#include "Vectors.h"
#include "Waves.h"
#include "DuckTarget.h"
#include "Ground.h"
#include "Shaders.h"
#include "Textures.h"
#include "QuadMesh.h"
#include <array>
#include "Gun.h"
#include "Bullet.h"
#include "SphereMesh.h"
#include <playsoundapi.h>

float vWidth = 650;  // Viewport width in pixels
float vHeight = 500; // Viewport height in pixels

int score = 0;
bool gameStarted = false;
bool mimicGameCameraPlacement = false;
// bool bulletShot = false;

// Light properties
GLfloat light_position0[] = {-4.0F, 8.0F, 8.0F, 1.0F};
GLfloat light_position1[] = {4.0F, 8.0F, 8.0F, 1.0F};
GLfloat light_diffuse[] = {1.0, 1.0, 1.0, 1.0};
GLfloat light_specular[] = {1.0, 1.0, 1.0, 1.0};
GLfloat light_ambient[] = {0.9F, 0.9F, 0.9F, 1.0F};

// Camera
Vector3 camera = Vector3(0.0f, 2.0f, 26.0f);
float camZoom = 16.0f; // Initial zoom (distance from booth)
const float camZoomMin = 6.0f, camZoomMax = 40.0f, camMoveLimitX = 12.0f, camMoveLimitY = -2.0f, camMoveLimitYMin = -30.0f;
float yaw = -90.0f, pitch = 0.0f, lastX = 400, lastY = 300, speed = 2.0f, sensitivity = 1.0f;
// Direction vector
Vector3 camDirection = Vector3(0.0f, 0.0f, -1.0);
Vector3 gunAxis = Vector3(0.0, 1.0, 0.0);
Vector2 gunRotation = Vector2(0.01, 0.01);

float worldRotation = 0;

// Mouse/Keyboard variables
int currentButton;
Vector2 mousePos;
float xAng, yAng;

bool hideBooth = false;
Waves *waves;
Ground *ground;
Bullet *bullet;

QuadMesh *boothBase;
QuadMesh *boothLeftPillar;
QuadMesh *boothRightPillar;
QuadMesh *boothRoof;

QuadMesh *gunHandle;
QuadMesh *gunBarrel;

QuadMesh *scoreboard;

Gun *gun;

SphereMesh *sphere;
QuadMesh *quad;

std::array<DuckTarget*, 6> ducks;
DuckTarget *duck_1;
DuckTarget *duck_2;
DuckTarget *duck_3;
DuckTarget *duck_4;
DuckTarget *duck_5;
DuckTarget *duck_6;

Shaders& shaders = Shaders::getInstance();
Textures texture;

void resetCameraPosition() {
  camera = Vector3(0.0f, -12.0f, 20.0f);
  camDirection = Vector3(0.0f, 0.0f, -1.0);
  mimicGameCameraPlacement = !mimicGameCameraPlacement;
}

float getThetaFromCamera(float adjacent, float opposite) {
    return std::atan2(opposite, adjacent);
}

float rad2Deg(float rad) {
  return rad * 180.0f / static_cast<float>(3.141592);
}
float deg2Rad(float degrees) {
    return degrees * static_cast<float>(3.141592) / 180.0f;
}

void initObjects() {
  shaders.setShaderMatrices(vWidth, vHeight, camera, camDirection);
  shaders.compileShaders();
  texture.initializeTextures();

  waves = new Waves();
  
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

  ducks[0] = duck_1;
  ducks[1] = duck_2;
  ducks[2] = duck_3;
  ducks[3] = duck_4;
  ducks[4] = duck_5;
  ducks[5] = duck_6;

  
  ground = new Ground();
  
  gun = new Gun();
  bullet = new Bullet();
  
  boothBase = new QuadMesh(8,3,4);
  boothLeftPillar = new QuadMesh(0.8, 7.5, 4);
  boothRightPillar = new QuadMesh(0.8, 7.5, 4);
  boothRoof = new QuadMesh(11.2, 1.5, 4);

  sphere = new SphereMesh(1);
  quad = new QuadMesh();

  gunHandle = new QuadMesh(0.5,0.5,2);
  gunBarrel = new QuadMesh(0.3,0.8,0.2);

  scoreboard = new QuadMesh(2,2,0);
}

void drawGround() {
  shaders.begin();
  shaders.position(0.0f, -20.0f, 0.0f);
  shaders.setShaderMatrices(vWidth, vHeight, camera, camDirection);
    texture.useTexture(0);
    ground->drawGround();
  shaders.end();
}
  
void drawDucks() {
  for(DuckTarget *duck : ducks) {
    duck->drawDuck();
  }
}

void drawBooth() {
  glPushMatrix();
    shaders.begin();
    texture.useTexture(0);
    shaders.position(0,-18,0);
    shaders.setShaderMatrices(vWidth, vHeight, camera, camDirection);
    if (!hideBooth) boothBase->drawQuadMesh();
    
    texture.useTexture(0);
    shaders.position(-9.5,-13.5,0);
    shaders.setShaderMatrices(vWidth, vHeight, camera, camDirection);
    boothLeftPillar->drawQuadMesh();
    
    texture.useTexture(0);
    shaders.position(9.5,-13.5,0);
    shaders.setShaderMatrices(vWidth, vHeight, camera, camDirection);
    boothRightPillar->drawQuadMesh();
    
    texture.useTexture(0);
    shaders.position(0,-4.5,0);
    shaders.setShaderMatrices(vWidth, vHeight, camera, camDirection);
    boothRoof->drawQuadMesh();
  shaders.end();
  
  waves->drawWaves();
  glPopMatrix();

}
void drawBullet() {
  bullet->setTrajectory(Vector2(xAng, yAng));
  bullet->drawBullet();
  glm::vec3 mhm = bullet->getCoords();
}

void drawGun() {
  texture.useTexture(1);
    shaders.position(camera.x,camera.y-3,camera.z-10);
    shaders.rotate2(-xAng, 0.0, 1.0, 0.0,
                    -yAng, 1.0, 0.0, 0.0);

    shaders.beginGunRelative();
      gunHandle->drawQuadMesh();
      
    shaders.scale(0.8,2,0.5);
    shaders.position(camera.x,camera.y-4,camera.z-10);
    shaders.rotate2(-xAng, 0.0, 1.0, 0.0,
                    -yAng, 1.0, 0.0, 0.0);

    shaders.beginGunRelative();
      gunHandle->drawQuadMesh();
  shaders.end();
}

void drawDuckHitbox() {
  float xMargin = 0.75;
  float yMargin = 0.7;
  for(DuckTarget *duck : ducks) {
    glm::vec3 hitboxCenter = duck->getCoords();
    glPushMatrix();
      glBegin(GL_QUADS);
        glVertex3f(hitboxCenter.x - xMargin, hitboxCenter.y - yMargin, hitboxCenter.z+0.4); // Bottom-left
        glVertex3f(hitboxCenter.x + xMargin, hitboxCenter.y - yMargin, hitboxCenter.z+0.4); // Bottom-right
        glVertex3f(hitboxCenter.x + xMargin, hitboxCenter.y + yMargin, hitboxCenter.z+0.4); // Top-right
        glVertex3f(hitboxCenter.x - xMargin, hitboxCenter.y + yMargin, hitboxCenter.z+0.4); // Top-left
      glEnd();
    glPopMatrix();
  }


}
void checkCollision(){
  glm::vec3 bulletCoords = bullet->getCoords();
  for(DuckTarget *duck : ducks) {
    if (duck->insideDuck(bulletCoords)) { 
      duck->hitDuck();
      PlaySound(TEXT("media/Undertaker.wav"), NULL, SND_ASYNC|SND_FILENAME);
      score++;
      bullet->resetBullet();
    }
  }
}

void drawBackground() {
  glPushMatrix();
  shaders.scale(60,60,60);
  shaders.rotate(worldRotation, 0.0,  1.0, 0.0);
  shaders.position(0,-15,0);
  shaders.begin();
  texture.useTexture(3);
    worldRotation+=0.001;
    sphere->drawSphereMesh();

    
  shaders.end();
  
  glPopMatrix();
}

void drawScore() {
  std::string scoreString = std::to_string(score);
  if (scoreString.length()<2) {
    scoreString = "0"+scoreString;
  }

  int digOnes = std::stoi(std::to_string(scoreString[1]-'0'));
  int digTens = std::stoi(std::to_string(scoreString[0]-'0'));

  shaders.position(-2,-8,0);
  shaders.begin();
    texture.useTextureNumber(digTens);
    scoreboard->drawQuadMesh();
    
    shaders.position(2,-8,0);
    shaders.begin();
      texture.useTextureNumber(digOnes);
      scoreboard->drawQuadMesh();
  shaders.end();
}

// Callback, called whenever GLUT determines that the window should be
// redisplayed or glutPostRedisplay() has been called.
void display(void) {
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

  glLoadIdentity();
  gluLookAt(camera.x, camera.y, camera.z,
            camera.x + camDirection.x, camera.y + camDirection.y, camera.z + camDirection.z,
            0.0f, 1.0f, 0.0f);

  // drawDuckHitbox(); // Uncomment to see duck hitbox

  drawBackground();
  drawDucks();
  drawBooth();
  drawGround();
  drawGun();
  drawBullet();
  checkCollision();
  drawScore();

  glutSwapBuffers(); // Double buffering, swap buffers
}

void animationHandler(int) {
  duck_1->animateDuck();
  duck_2->animateDuck();
  duck_3->animateDuck();
  duck_4->animateDuck();
  duck_5->animateDuck();
  duck_6->animateDuck();

  glutPostRedisplay();
  glutTimerFunc(30, animationHandler, 0);
}

// Callback, called at initialization and whenever user resizes the window.
void reshape(int w, int h) {
  shaders.setShaderMatrices(vWidth, vHeight, camera, camDirection);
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

// Callback, handles input from the keyboard, non-arrow keys
void keyboard(unsigned char key, int x, int y) {
  // active if game hasnt started - adds camera movement
  if (!mimicGameCameraPlacement) {
    switch (key) {
      case 'a':
        camera.x-=2;
        break;
      case 'w':
        camera.y+=4;
        break;
      case 's':
        camera.y-=4;
        break;
      case 'd':
        camera.x+=2;
        break;
      case 'f':
        duck_1->hitDuck();
        break;
    }
  }

  // always active
  switch (key) {
    case 'r':
      if (!gameStarted) {
        glutTimerFunc(0, animationHandler, -1);
      }
      gameStarted = true;
      break;
    case 'h':
      hideBooth = !hideBooth;
      break;
    case 'p':
      camera = Vector3(0.0f, -12.0f, 20.0f);
      camDirection = Vector3(0.0f, 0.0f, -1.0);
      mimicGameCameraPlacement = !mimicGameCameraPlacement;
      break;
    case 27: // ESC
      exit(0);
    case 32: // Space
      bullet->shootBullet(xAng, yAng);
      break;
  }
  glutPostRedisplay(); // Trigger a window redisplay
}

// Mouse button callback - use only if you want to
void mouse(int button, int state, int x, int y) {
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

void updateCameraDirection() {
  float radYaw = yaw * 3.14 / 180.0f;
  float radPitch = pitch * 3.14 / 180.0f;

  camDirection.x = cos(radYaw) * cos(radPitch);
  camDirection.y = sin(radPitch);
  camDirection.z = sin(radYaw) * cos(radPitch);
}

// Mouse motion callback - use only if you want to
void mouseMotionHandler(int xMouse, int yMouse) {
  mousePos = Vector2((xMouse/vWidth),(yMouse/vHeight)); 

  // radians between gun and cursor
  xAng= getThetaFromCamera(8,camera.x+(30*mousePos.x-15))/3;
  yAng= getThetaFromCamera(8,camera.y+(30*mousePos.y-15)+10)/3;

  // keeps gun within range, x e (-50, 50), y e (-25, 25)
  if(std::abs(rad2Deg(xAng))>50/3) { 
    if((rad2Deg(xAng))>50/3) xAng = deg2Rad(50/3);
    else xAng = deg2Rad(-50/3);
  }
  if(std::abs(rad2Deg(yAng))>25/3) { 
    if((rad2Deg(yAng))>25/3) yAng = deg2Rad(25/3);
    else yAng = deg2Rad(-25/3);
  }
  
  // if game starts- remove all camera movement functionality
  if (!mimicGameCameraPlacement) {
    if (currentButton == GLUT_RIGHT_BUTTON) {
      // Zoom in/out
      float dy = yMouse - lastY;
      lastY = yMouse;
      camZoom -= dy * 0.2f; // Sensitivity
      camera.z = camZoom;
    }
    else if (currentButton == GLUT_LEFT_BUTTON) {
      // Rotate camera around booth
      float dx = xMouse - lastX;
      float dy = yMouse - lastY;
      lastX = xMouse;
      lastY = yMouse;
      yaw += dx * 0.3f; // Sensitivity
      pitch -= dy * 0.3f;
      updateCameraDirection();
    }
    glutPostRedisplay();
  }
}

// Set up OpenGL. For viewport and projection setup see reshape().
void initOpenGL(int w, int h) {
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

int main(int argc, char **argv) {
  // Initialize GLUT
  glutInit(&argc, argv);
  glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
  glutInitWindowSize(vWidth, vHeight);
  glutInitWindowPosition(200, 30);
  glutCreateWindow("Carnival Target Shooter Game");
  glewInit();
  initOpenGL(vWidth, vHeight);
  initObjects();
  resetCameraPosition();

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