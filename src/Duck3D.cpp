/*******************************************************************
                   Hierarchical Multi-Part Model Example
********************************************************************/
#include <Duck.h>

// #include <stdlib.h>
// #include <stdio.h>
// #include <string.h>
// #include <math.h>
// #include <gl/glut.h>
// #include <utility>
// #include <vector>
#include "CubeMesh.h"
#include "QuadMesh.h"
#include "Vectors.h"

const int vWidth = 650;  // Viewport width in pixels
const int vHeight = 500; // Viewport height in pixels

// Note how everything depends on robot body dimensions so that can scale entire
// robot proportionately just by changing robot body scale
float robotBodyWidth = 8.0;
float robotBodyLength = 10.0;
float robotBodyDepth = 6.0;
float headWidth = 0.4 * robotBodyWidth;
float headLength = headWidth;
float headDepth = headWidth;
float upperArmLength = robotBodyLength;
float upperArmWidth = 0.125 * robotBodyWidth;
float gunLength = upperArmLength / 4.0;
float gunWidth = upperArmWidth;
float gunDepth = upperArmWidth;
float stanchionLength = robotBodyLength;
float stanchionRadius = 0.1 * robotBodyDepth;
float baseWidth = 2 * robotBodyWidth;
float baseLength = 0.25 * stanchionLength;

// Control Robot body rotation on base
float robotAngle = 0.0;

// Control arm rotation
float shoulderAngle = -40.0;
float gunAngle = -25.0;

// Spin Cube Mesh
float cubeAngle = 0.0;

// Lighting/shading and material properties for robot - upcoming lecture - just
// copy for now Robot RGBA material properties (NOTE: we will learn about this
// later in the semester)
GLfloat duckBody_mat_ambient[] =   {0.8f, 0.8f, 0.0f, 0.2f};
GLfloat duckBody_mat_specular[] =  {0.9f, 0.9f, 0.9f, 1.0f};
GLfloat duckBody_mat_diffuse[] =   {0.1f, 0.1f, 0.2f, 1.0f};
GLfloat duckBody_mat_shininess[] = {80.0F};

GLfloat duckBeak_mat_ambient[] =   {1.0f, 0.3f, 0.0f, 0.2f};
GLfloat duckBeak_mat_specular[] =  {0.9f, 0.9f, 0.9f, 1.0f};
GLfloat duckBeak_mat_diffuse[] =   {0.1f, 0.1f, 0.2f, 1.0f};
GLfloat duckBeak_mat_shininess[] = {80.0F};

GLfloat booth_mat_ambient[]   = {0.1f, 0.1f, 0.1f, 1.0f}; 
GLfloat booth_mat_diffuse[]   = {0.2f, 0.2f, 0.2f, 1.0f};
GLfloat booth_mat_specular[]  = {0.0f, 0.0f, 0.0f, 1.0f}; 
GLfloat booth_mat_shininess[] = {0.0f};                   

GLfloat boothRoof_mat_ambient[]   = {0.02f, 0.01f, 0.01f, 1.0f}; 
GLfloat boothRoof_mat_diffuse[]   = {0.15f, 0.07f, 0.03f, 1.0f}; 
GLfloat boothRoof_mat_specular[]  = {0.02f, 0.01f, 0.01f, 1.0f}; 
GLfloat boothRoof_mat_shininess[] = {0.0f};

GLfloat waves_mat_diffuse[]   = {0.6f, 0.85f, 1.0f, 1.0f};  
GLfloat waves_mat_specular[]  = {0.1f, 0.2f, 0.3f, 1.0f};   
GLfloat waves_mat_shininess[] = {5.0f};                     
               

GLfloat robotBody_mat_ambient[] = {0.0f, 0.0f, 0.0f, 1.0f};
GLfloat robotBody_mat_specular[] = {0.9f, 0.9f, 0.9f, 1.0f};
GLfloat robotBody_mat_diffuse[] = {0.1f, 0.35f, 0.1f, 1.0f};
GLfloat robotBody_mat_shininess[] = {150.0F};

GLfloat robotArm_mat_ambient[] = {0.0215f, 0.1745f, 0.0215f, 0.55f};
GLfloat robotArm_mat_diffuse[] = {0.5f, 0.0f, 0.0f, 1.0f};
GLfloat robotArm_mat_specular[] = {0.7f, 0.6f, 0.6f, 1.0f};
GLfloat robotArm_mat_shininess[] = {32.0F};

GLfloat gun_mat_ambient[] = {0.0f, 0.0f, 0.0f, 1.0f};
GLfloat gun_mat_diffuse[] = {0.01f, 0.0f, 0.01f, 0.01f};
GLfloat gun_mat_specular[] = {0.5f, 0.5f, 0.5f, 1.0f};
GLfloat gun_mat_shininess[] = {100.0F};

GLfloat robotLowerBody_mat_ambient[] = {0.25f, 0.25f, 0.25f, 1.0f};
GLfloat robotLowerBody_mat_diffuse[] = {0.4f, 0.4f, 0.4f, 1.0f};
GLfloat robotLowerBody_mat_specular[] = {0.774597f, 0.774597f, 0.774597f, 1.0f};
GLfloat robotLowerBody_mat_shininess[] = {76.8F};

// Light properties
GLfloat light_position0[] = {-4.0F, 8.0F, 8.0F, 1.0F};
GLfloat light_position1[] = {4.0F, 8.0F, 8.0F, 1.0F};
GLfloat light_diffuse[] = {1.0, 1.0, 1.0, 1.0};
GLfloat light_specular[] = {1.0, 1.0, 1.0, 1.0};
GLfloat light_ambient[] = {0.9F, 0.9F, 0.9F, 1.0F};

// Mouse button
int currentButton;

// A template cube mesh
CubeMesh *cubeMesh = NULL;

// A flat open mesh
QuadMesh *groundMesh = NULL;

// Default Ground Mesh Size
int meshSize = 16;

// Camera
float camX = 0.0f, camY = -18.0f, camZ = 16.0f;
float yaw = -90.0f, pitch = 0.0f;
float lastX = 400, lastY = 300;
bool firstMouse = true;
float speed = 2.0f;
float sensitivity = 1.0f;

// Direction vector
float dirX = 0.0f, dirY = 0.0f, dirZ = -1.0f;

// Waves Dimensions
int numWaves = 6;           
float wallLength = 10.0f;   
float wallHeight = 2.0f;    
float waveAmplitude = 1.0f;
int segments = 100;        
float dx = wallLength / segments;
float frequency = numWaves * 2.0f * 3.14 / wallLength; // Use M_PI for precision

// Duck dimensions
float duckBodyScaleX = 1.0f, duckBodyScaleY = 0.833f * duckBodyScaleX, duckBodyScaleZ = 0.833f * duckBodyScaleX;
float duckHeadScale = 0.5f * duckBodyScaleX;
float duckBeakScaleX = 0.3f * duckHeadScale, duckBeakScaleY = 0.6f * duckHeadScale, duckBeakScaleZ = duckHeadScale;
float duckTailScaleX = 0.5f * duckBodyScaleY, duckTailScaleY = 0.5f * duckBodyScaleY, duckTailScaleZ = 0.5f * duckBodyScaleX ;
float duckXPos = -6.3, duckStartingYPos = -15, duckYPos = duckStartingYPos + (wallHeight + waveAmplitude * sin(frequency * (duckXPos*0.62)));
float spin = 0.0f;
bool duckHit = false;
bool hasBeenHitOnce = false;
// Booth Dimensions
float boothWidth = 16.0f;
float boothHeight = 6.0f;
// float boothDepth = 4.0f;
float boothDepth = 0.1f;



// Prototypes for functions in this module
void initOpenGL(int w, int h);
void display(void);
void reshape(int w, int h);
void mouse(int button, int state, int x, int y);
void mouseMotionHandler(int xMouse, int yMouse);
void keyboard(unsigned char key, int x, int y);
void functionKeys(int key, int x, int y);
void animationHandler(int param);
void drawRobot();
void drawBody();
void drawHead();
void drawLowerBody();
void drawLeftArm();
void drawRightArm();
// Camera Movement functions
void updateCameraDirection();
void passiveMotion(int x, int y);

void drawGroundMesh();
void drawBooth();
void drawWaves();

void animateDuck();


void drawDuckBody() {
  glPushMatrix();
      glMaterialfv(GL_FRONT, GL_AMBIENT, duckBody_mat_ambient);
      glMaterialfv(GL_FRONT, GL_SPECULAR, duckBody_mat_specular);
      glMaterialfv(GL_FRONT, GL_DIFFUSE, duckBody_mat_diffuse);
      glMaterialfv(GL_FRONT, GL_SHININESS, duckBody_mat_shininess);
      glTranslatef(0.0f, 0.0f, 0.0f);
      glScalef(duckBodyScaleX, duckBodyScaleY, duckBodyScaleZ);
      glutSolidSphere(1.0, 20, 20);
  glPopMatrix();
}

void drawDuckTail() {
  glPushMatrix();
      glTranslatef(-0.6f * duckBodyScaleX, 0.2f * duckBodyScaleY, 0.0f); // relative to body
      glRotatef(-90, 0.0f, 1.0f, 0.0f);
      glRotatef(-60, 1.0f, 0.0f, 0.0f);
      glScalef(duckTailScaleX, duckTailScaleY, duckTailScaleZ);
      gluCylinder(gluNewQuadric(), 1.0f, 0.3f, 1.5, 20, 20);
  glPopMatrix();
}


void drawDuckBeak() {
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


void drawDuckHead() {
  glPushMatrix();
      glTranslatef(0.8f * duckBodyScaleX, 1.0f * duckBodyScaleY, 0.0f); // relative to body
      glScalef(duckHeadScale, duckHeadScale, duckHeadScale);
      gluSphere(gluNewQuadric(), 1.0f, 20, 20);
      drawDuckBeak(); // Beak nested inside head
  glPopMatrix();
}
float spinX=0;
enum DuckPhase { TOP_STRAIGHT, RIGHT_ARC, BOTTOM_STRAIGHT, LEFT_ARC };
DuckPhase duckPhase = TOP_STRAIGHT;
void drawDuck() {
  glPushMatrix();
    glTranslatef(duckXPos, duckYPos, 0);
    // glRotatef(spin,0,0,1.0);
    if(duckHit){
      if(abs(spinX)<90){
        glRotatef(spinX,-1.0,0,0);
        spinX+=2;
      } else {
        spinX=90;
        glRotatef(spinX,-1.0,0,0);
      }
    } 
    drawDuckBody();
    drawDuckTail(); 
    drawDuckHead();
  glPopMatrix();
}

int main(int argc, char **argv) {
  // Initialize GLUT
  glutInit(&argc, argv);
  glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
  glutInitWindowSize(vWidth, vHeight);
  glutInitWindowPosition(200, 30);
  glutCreateWindow("Carnival Target Shooter Game");

  // Initialize GL
  initOpenGL(vWidth, vHeight);

  // Register callback functions
  glutDisplayFunc(display);
  glutReshapeFunc(reshape);
  glutMouseFunc(mouse);
  glutMotionFunc(mouseMotionHandler);
  glutKeyboardFunc(keyboard);
  glutPassiveMotionFunc(passiveMotion);
  glutSpecialFunc(functionKeys);

  // Start event loop, never returns
  glutMainLoop();

  return 0;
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
  glEnable(GL_DEPTH_TEST); // Remove hidded surfaces
  glShadeModel(GL_SMOOTH); // Use smooth shading, makes boundaries between
                           // polygons harder to see
  glClearColor(0.4F, 0.4F, 0.4F, 0.0F); // Color and depth for glClear
  glClearDepth(1.0f);
  glEnable(GL_NORMALIZE); // Renormalize normal vectors
  glHint(GL_PERSPECTIVE_CORRECTION_HINT, GL_NICEST); // Nicer perspective

  glMatrixMode(GL_MODELVIEW);
  glLoadIdentity();

  // Other initializatuion
  // Set up ground quad mesh
  Vector3 origin = Vector3(-16.0f, 0.0f, 16.0f);
  Vector3 dir1v = Vector3(1.0f, 0.0f, 0.0f);
  Vector3 dir2v = Vector3(0.0f, 0.0f, -1.0f);
  groundMesh = new QuadMesh(meshSize, 32.0);
  groundMesh->InitMesh(meshSize, origin, 32.0, 32.0, dir1v, dir2v);

  Vector3 ambient = Vector3(0.0f, 0.05f, 0.0f);
  Vector3 diffuse = Vector3(0.4f, 0.8f, 0.4f);
  Vector3 specular = Vector3(0.04f, 0.04f, 0.04f);
  float shininess = 0.2;
  groundMesh->SetMaterial(ambient, diffuse, specular, shininess);

  cubeMesh = new CubeMesh();
  ambient = Vector3(0.05f, 0.00f, 0.0f);
  diffuse = Vector3(0.05f, 0.0f, 0.0f);
  specular = Vector3(0.5f, 0.5f, 0.5f);
  shininess = 4.0;
  cubeMesh->setMaterial(ambient, diffuse, specular, shininess);
}

// Callback, called whenever GLUT determines that the window should be
// redisplayed or glutPostRedisplay() has been called.
void display(void) {
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

  glLoadIdentity(); // M = I
  // Create Viewing Matrix V
  // Set up the camera at position (0, 6, 22) looking at the origin, up along
  // positive y axis
  gluLookAt(camX, camY, camZ,
            camX + dirX, camY + dirY, camZ + dirZ,
            0.0f, 1.0f, 0.0f);

  // Draw Robot
  // Apply modelling transformations M to move robot
  // ModelView matrix is set to IV, where I is identity matrix
  // M = IV
  drawDuck();
  // drawRobot();
  drawBooth();
  drawGroundMesh();

  glutSwapBuffers(); // Double buffering, swap buffers
}

void drawRobot() {
  glPushMatrix(); // copy M = IV and push onto the stack

  glPushMatrix(); // copy M = IV and push onto the stack
  // spin entire robot (except base) on base plate.
  glRotatef(robotAngle, 0.0, 1.0, 0.0); // M = I V R_y(robotAngle)
  drawBody();
  drawHead();
  drawLeftArm();
  drawRightArm();
  glPopMatrix(); // restore M = IV

  // don't want to spin fixed base plate for this robot example so this is done
  // outside of robot push/pop above so it doesn't "inherit" the R_y(robotAngle)
  drawLowerBody();

  glPopMatrix();
}

void drawBody() {
  glMaterialfv(GL_FRONT, GL_AMBIENT, robotBody_mat_ambient);
  glMaterialfv(GL_FRONT, GL_SPECULAR, robotBody_mat_specular);
  glMaterialfv(GL_FRONT, GL_DIFFUSE, robotBody_mat_diffuse);
  glMaterialfv(GL_FRONT, GL_SHININESS, robotBody_mat_shininess);

  // Isolate scale of robot body
  glPushMatrix(); // M = I V R_y(robotAngle) copy and push onto stack
  glScalef(robotBodyWidth, robotBodyLength,
           robotBodyDepth); // M = I V R_y(robotAngle) S
  glutSolidCube(1.0);
  glPopMatrix(); // M = I V R_y(robotAngle)
}

void drawHead() {
  // Set robot material properties per body part. Can have seperate material
  // properties for each part
  glMaterialfv(GL_FRONT, GL_AMBIENT, robotBody_mat_ambient);
  glMaterialfv(GL_FRONT, GL_SPECULAR, robotBody_mat_specular);
  glMaterialfv(GL_FRONT, GL_DIFFUSE, robotBody_mat_diffuse);
  glMaterialfv(GL_FRONT, GL_SHININESS, robotBody_mat_shininess);

  glPushMatrix();
  // Position head with respect to its parent part (the body)
  glTranslatef(0, 0.5 * robotBodyLength + 0.5 * headLength,
               0); // this will be done last

  // "Build" Head (i.e. scale it and draw it)
  glPushMatrix();
  glScalef(headWidth, headLength, headWidth);
  glutSolidCube(1.0);
  glPopMatrix();

  glPopMatrix();
}

void drawLowerBody() {
  glMaterialfv(GL_FRONT, GL_AMBIENT, robotLowerBody_mat_ambient);
  glMaterialfv(GL_FRONT, GL_SPECULAR, robotLowerBody_mat_specular);
  glMaterialfv(GL_FRONT, GL_DIFFUSE, robotLowerBody_mat_diffuse);
  glMaterialfv(GL_FRONT, GL_SHININESS, robotLowerBody_mat_shininess);

  glPushMatrix();
  // Position stanchion and base plate with respect to parent part (the body)
  glTranslatef(0, -1.5 * robotBodyLength, 0.0); // this will be done last

  // stanchion
  glPushMatrix();
  glScalef(stanchionRadius, stanchionLength, stanchionRadius);
  glRotatef(-90.0, 1.0, 0.0, 0.0);
  gluCylinder(gluNewQuadric(), 1.0, 1.0, 1.0, 20, 10);
  glPopMatrix();

  // base plate
  glPushMatrix();
  // Position base with respect to parent stanchion
  glTranslatef(0.0, -0.25 * stanchionLength, 0.0);
  // Build base
  glScalef(baseWidth, baseLength, baseWidth);
  // glRotatef(-90.0, 1.0, 0.0, 0.0);
  glutSolidCube(1.0);
  glPopMatrix();

  glPopMatrix();
}

void drawLeftArm() {
  glMaterialfv(GL_FRONT, GL_AMBIENT, robotArm_mat_ambient);
  glMaterialfv(GL_FRONT, GL_SPECULAR, robotArm_mat_specular);
  glMaterialfv(GL_FRONT, GL_DIFFUSE, robotArm_mat_diffuse);
  glMaterialfv(GL_FRONT, GL_SHININESS, robotArm_mat_shininess);

  glPushMatrix();
  // Position arm with respect to parent body
  glTranslatef(0.5 * robotBodyWidth + 0.5 * upperArmWidth, 0,
               0.0); // this will be done last

  // build arm
  glPushMatrix();
  glScalef(upperArmWidth, upperArmLength, upperArmWidth);
  glutSolidCube(1.0);
  glPopMatrix();

  glPopMatrix();
}

void drawRightArm() {
  glMaterialfv(GL_FRONT, GL_AMBIENT, robotArm_mat_ambient);
  glMaterialfv(GL_FRONT, GL_SPECULAR, robotArm_mat_specular);
  glMaterialfv(GL_FRONT, GL_DIFFUSE, robotArm_mat_diffuse);
  glMaterialfv(GL_FRONT, GL_SHININESS, robotArm_mat_shininess);

  glPushMatrix();

  // Rotate arm at shoulder
  glTranslatef(-(0.5 * robotBodyWidth + 0.5 * upperArmWidth),
               0.5 * upperArmLength, 0.0);
  glRotatef(shoulderAngle, 1.0, 0.0, 0.0);
  glTranslatef((0.5 * robotBodyWidth + 0.5 * upperArmWidth),
               -0.5 * upperArmLength, 0.0);

  // Position arm and gun with respect to parent body
  glTranslatef(-(0.5 * robotBodyWidth + 0.5 * upperArmWidth), 0, 0.0);

  // build arm
  glPushMatrix();
  glScalef(upperArmWidth, upperArmLength, upperArmWidth);
  glutSolidCube(1.0);
  glPopMatrix();

  //  Gun
  glMaterialfv(GL_FRONT, GL_AMBIENT, gun_mat_ambient);
  glMaterialfv(GL_FRONT, GL_SPECULAR, gun_mat_specular);
  glMaterialfv(GL_FRONT, GL_DIFFUSE, gun_mat_diffuse);
  glMaterialfv(GL_FRONT, GL_SHININESS, gun_mat_shininess);

  glPushMatrix();
  // rotate gun
  glTranslatef(-(0.5 * robotBodyWidth + 0.5 * upperArmWidth),
               -(0.5 * upperArmLength), 0.0);
  glRotatef(gunAngle, 1.0, 0.0, 0.0);
  glTranslatef((0.5 * robotBodyWidth + 0.5 * upperArmWidth),
               (0.5 * upperArmLength), 0.0);

  // Position gun with respect to parent arm
  glTranslatef(0, -(0.5 * upperArmLength + 0.5 * gunLength), 0.0);

  // build gun
  glScalef(gunWidth, gunLength, gunDepth);
  glutSolidCube(1.0);
  glPopMatrix();

  glPopMatrix();
}

// Callback, called at initialization and whenever user resizes the window.
void reshape(int w, int h) {
  // Set up viewport, projection, then change to modelview matrix mode -
  // display function will then set up camera and do modeling transforms.
  glViewport(0, 0, (GLsizei)w, (GLsizei)h);

  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();
  gluPerspective(60.0, (GLdouble)w / h, 0.2, 140.0);

  glMatrixMode(GL_MODELVIEW);
  glLoadIdentity();

  // Set up the camera at position (0, 6, 22) looking at the origin, up along
  // positive y axis
  gluLookAt(0.0, 6.0, 22.0, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0);
}

bool stop = false;

void drawGroundMesh() {
  glPushMatrix();
    glTranslatef(0.0, -20.0, 0.0);
    groundMesh->DrawMesh(meshSize);
  glPopMatrix();
}

void drawBoothBase() {
    glMaterialfv(GL_FRONT, GL_AMBIENT, booth_mat_ambient);
    glMaterialfv(GL_FRONT, GL_SPECULAR, booth_mat_specular);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, booth_mat_diffuse);
    glMaterialfv(GL_FRONT, GL_SHININESS, booth_mat_shininess);
    glTranslatef(0.0, -18, 0);
    glScalef(boothWidth,boothHeight,boothDepth);
    glutSolidCube(1);
}

void drawBoothPillers() {
    // Left piller
    glPushMatrix();
    glScalef(0.1,2.5,1);
    glTranslatef(-6.0,0.3,0);
    glutSolidCube(1);
    glPopMatrix();    
    // Right piller
    glPushMatrix();
    glScalef(0.1,2.5,1);
    glTranslatef(6.0,0.3,0);
    glutSolidCube(1);
    glPopMatrix();
}

void drawBoothRoof() {
  glPushMatrix();
  glMaterialfv(GL_FRONT, GL_AMBIENT, boothRoof_mat_ambient);
  glMaterialfv(GL_FRONT, GL_SPECULAR, boothRoof_mat_specular);
  glMaterialfv(GL_FRONT, GL_DIFFUSE, boothRoof_mat_diffuse);
  glMaterialfv(GL_FRONT, GL_SHININESS, boothRoof_mat_shininess);
    glScalef(1.4,0.5,1);
    glTranslatef(0,4.5,0);
    glutSolidCube(1);
  glPopMatrix();
}

void drawBooth() {
  glPushMatrix();
    drawBoothBase();
    drawBoothPillers();
    drawBoothRoof();
    drawWaves();
  glPopMatrix();
}


void drawWaves() {
    glTranslatef(-0.5,0.5,0);
    glScalef(0.1,0.1,1);
    glMaterialfv(GL_FRONT, GL_SPECULAR, waves_mat_specular);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, waves_mat_diffuse);
    glMaterialfv(GL_FRONT, GL_SHININESS, waves_mat_shininess);
    glBegin(GL_QUADS);
    for (int i = 0; i < segments; ++i) {
        float x0 = i * dx;
        float x1 = (i + 1) * dx;

        float y0 = (wallHeight + waveAmplitude * sin(frequency * x0))+0.5;
        float y1 = (wallHeight + waveAmplitude * sin(frequency * x1))+0.5;

        // Front face quad
        glColor3f(0.6f, 0.6f, 0.6f); // Gray wall
        glVertex3f(x0, 0.0f, 0.0f);  // Bottom left
        glVertex3f(x1, 0.0f, 0.0f);  // Bottom right
        glVertex3f(x1, y1, 0.0f);    // Top right
        glVertex3f(x0, y0, 0.0f);    // Top left
    }
    glEnd();
}


const float leftX   = -7.5f;                          // leftmost point
const float rightX  =  7.5f;                          // start arc on right
const float topY0 = duckStartingYPos + wallHeight;    // raise top line
const float botY0 = duckStartingYPos - 1.0f;              // lower bottom line
const float R = 0.5f * (topY0 - botY0);                   // recompute radius

const float cy      = 0.5f * (topY0 + botY0);
const float cxR     = rightX;                         // right arc center x
const float cxL     = leftX;                          // left arc center x

// Motion parameters
const float xSpeedFactor = 1.5f;    // 1.0 = baseline, >1 = faster along x
const float linSpeed     = 0.06f * xSpeedFactor;  // increased horizontal speed
const float freq         = frequency;             // same frequency
const float amp          = waveAmplitude;         // same amplitude


inline float deg2rad(float d){ return d * 3.14159265f / 180.0f; }

// DuckPhase duckPhase = TOP_STRAIGHT;
float arcThetaDeg = 90.0f;  // used on arcs only (90°→-90° clockwise)

void animateDuck(int){
    // keep arc angular speed matched to linear speed: v = R * ω
    const float angSpeedDeg = (linSpeed / R) * (180.0f / 3.14159265f);

    switch (duckPhase){
      case TOP_STRAIGHT: {
          duckXPos += linSpeed;                                   // faster forward
          duckYPos  = topY0 + amp * sinf(freq * duckXPos*0.66);        // same wave
          spin      = 0.0f;
          if (duckXPos >= rightX) {                               // at 7.5, start arc
              arcThetaDeg = 90.0f;
              duckPhase   = RIGHT_ARC;
          }
      } break;

      case RIGHT_ARC: {
          arcThetaDeg -= angSpeedDeg;             // clockwise 90°→-90°
          float th = deg2rad(arcThetaDeg);
          duckXPos = cxR + R * cosf(th);
          duckYPos = cy  + R * sinf(th);
          spin     = arcThetaDeg - 90.0f;         // tangent direction
          if (arcThetaDeg <= -90.0f) {
              duckPhase = BOTTOM_STRAIGHT;
          }
      } break;

      case BOTTOM_STRAIGHT: {
          duckXPos -= linSpeed;
          // duckYPos  = botY0 + amp * sinf(freq * duckXPos); // keep waves if wanted
          spin      = 180.0f;                   // facing left
          if (duckXPos <= leftX) {              // enter left arc
              arcThetaDeg = -90.0f;             // start at bottom of circle
              duckPhase   = LEFT_ARC;
          }
      } break;

      case LEFT_ARC: {
        arcThetaDeg -= angSpeedDeg;                 // clockwise: -90° → -270°
        float th = deg2rad(arcThetaDeg);
        duckXPos = cxL + R * cosf(th);              // left arc center
        duckYPos = cy  + R * sinf(th);
        spin = arcThetaDeg - 90.0f;
        if (arcThetaDeg <= -270.0f) {               // reached the TOP
            duckPhase = TOP_STRAIGHT;
            duckHit=false;
            spinX=0;

        }
      } break;
    }

    glutPostRedisplay();
    glutTimerFunc(30, animateDuck, 0);
}


// Callback, handles input from the keyboard, non-arrow keys
void keyboard(unsigned char key, int x, int y) {
   // Normalize direction vector
    float len = sqrt(dirX * dirX + dirY * dirY + dirZ * dirZ);
    float normDirX = dirX / len;
    float normDirZ = dirZ / len;

    // Compute right vector (cross product of direction and up)
    float rightX = -normDirZ;
    float rightZ = normDirX;

    switch (key) {
        case 'r': 
            glutTimerFunc(0, animateDuck, -1);
            break;
        case 'f': 
            duckHit = true;
            hasBeenHitOnce = true;
            break;
        case 'w': // Move forward
            camX += normDirX * speed;
            camZ += normDirZ * speed;
            break;
        case 's': // Move backward
            camX -= normDirX * speed;
            camZ -= normDirZ * speed;
            break;
        case 'a': // Strafe left
            camX -= rightX * speed;
            camZ -= rightZ * speed;
            break;
        case 'd': // Strafe right
            camX += rightX * speed;
            camZ += rightZ * speed;
            break;
        case 'q': // Strafe right
            camY -= 0.2 * speed;
            break;
        case 'e': // Strafe right
            camY += 0.2 * speed;
            break;
        case 27: // ESC
            exit(0);
    }

  glutPostRedisplay(); // Trigger a window redisplay
}

void animationHandler(int param) {
  if (!stop) {
    shoulderAngle += 1.0;
    cubeAngle += 2.0;
    glutPostRedisplay();
    glutTimerFunc(10, animationHandler, 0);
  }
}

// Callback, handles input from the keyboard, function and arrow keys
void functionKeys(int key, int x, int y) {
  // Help key
  if (key == GLUT_KEY_F1) {
  }
  // Do transformations with arrow keys
  // else if (...)   // GLUT_KEY_DOWN, GLUT_KEY_UP, GLUT_KEY_RIGHT,
  // GLUT_KEY_LEFT
  //{
  //}

  glutPostRedisplay(); // Trigger a window redisplay
}

// Mouse button callback - use only if you want to
void mouse(int button, int state, int x, int y) {
  currentButton = button;

  switch (button) {
  case GLUT_LEFT_BUTTON:
    if (state == GLUT_DOWN) {
      ;
    }
    break;
  case GLUT_RIGHT_BUTTON:
    if (state == GLUT_DOWN) {
      ;
    }
    break;
  default:
    break;
  }

  glutPostRedisplay(); // Trigger a window redisplay
}

// Mouse motion callback - use only if you want to
void mouseMotionHandler(int xMouse, int yMouse) {
  if (currentButton == GLUT_LEFT_BUTTON) {
    ;
  }

  glutPostRedisplay(); // Trigger a window redisplay
}

void updateCameraDirection() {
    float radYaw = yaw * 3.14 / 180.0f;
    float radPitch = pitch * 3.14 / 180.0f;

    dirX = cos(radYaw) * cos(radPitch);
    dirY = sin(radPitch);
    dirZ = sin(radYaw) * cos(radPitch);
}


void passiveMotion(int x, int y) {
    if (firstMouse) {
        lastX = x;
        lastY = y;
        firstMouse = false;
    }

    float offsetX = x - lastX;
    float offsetY = lastY - y;
    lastX = x;
    lastY = y;

    offsetX *= sensitivity;
    offsetY *= sensitivity;

    yaw += offsetX;
    pitch += offsetY;

    if (pitch > 89.0f) pitch = 89.0f;
    if (pitch < -89.0f) pitch = -89.0f;

    updateCameraDirection();
    glutPostRedisplay();
}