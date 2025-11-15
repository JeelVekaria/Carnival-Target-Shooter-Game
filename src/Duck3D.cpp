/*******************************************************************
                   Carnival Target Shooter Game
********************************************************************/
#include <Duck.h>
#include "CubeMesh.h"
#include "QuadMesh.h"
#include "Vectors.h"
#include "Booth.h"
#include "DuckTarget.h"

int vWidth = 650;  // Viewport width in pixels
int vHeight = 500; // Viewport height in pixels
glm::mat4 projection;
bool gameStarted = false;
// Lighting/shading and material properties for robot - upcoming lecture - just
// copy for now Robot RGBA material properties (NOTE: we will learn about this
// later in the semester)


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
Waves *waves = new Waves();
DuckTarget *duck_1;
DuckTarget *duck_2;
DuckTarget *duck_3;
DuckTarget *duck_4;
DuckTarget *duck_5;
DuckTarget *duck_6;


// Prototypes for functions in this module
void initOpenGL(int w, int h);
void display(void);
void reshape(int w, int h);
void mouse(int button, int state, int x, int y);
void mouseMotionHandler(int xMouse, int yMouse);
void keyboard(unsigned char key, int x, int y);

// Camera Movement functions
void updateCameraDirection();

void animationHandler();
void drawGround();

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
      "media/image.png",
      SOIL_LOAD_AUTO,
      SOIL_CREATE_NEW_ID,
      SOIL_FLAG_INVERT_Y // flip Y so UVs match OpenGL coords
  );
  texture[1] = SOIL_load_OGL_texture(
      "media/image2.png",
      SOIL_LOAD_AUTO,
      SOIL_CREATE_NEW_ID,
      SOIL_FLAG_INVERT_Y // flip Y so UVs match OpenGL coords
  );
  texture[2] = SOIL_load_OGL_texture(
      "media/image3.png",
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

void initObjects()
{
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
  initObjects();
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
  // Normalize direction vector
  float len = sqrt(dirX * dirX + dirY * dirY + dirZ * dirZ);
  float normDirX = dirX / len;
  float normDirZ = dirZ / len;

  switch (key)
  {
  case 'r':
    if (!gameStarted)
    {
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