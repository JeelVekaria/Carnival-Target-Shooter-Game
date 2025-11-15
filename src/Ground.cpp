#include <string>
#include <iostream>
#include <fstream>
#include <vector>
#include <ctime>
#include <cstring>

#include <GL/glew.h>
#ifdef _WIN32
#include <GL/wglew.h> // For wglSwapInterval
#endif

#include <GL/freeglut.h>

#define GLM_FORCE_RADIANS
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtx/transform.hpp>
#include <glm/gtx/quaternion.hpp>

#include "Vectors.h"
#include "Ground.h"

Ground::Ground () {
    GLfloat squareVertices2[] = {
        // First triangle
        -15.0f, 0.0f, -15.0f, 0.0f, 1.0f,  // back-left  __.
        15.0f, 0.0f,  -15.0f, 1.0f, 1.0f,  // back-right \ |.
        15.0f, 0.0f,   15.0f, 1.0f, 0.4,  // near-right     \|.

        // Second triangle
        15.0f, 0.0f,   15.0f, 1.0f, 0.4f,  // near-right    |\  .   
        -15.0f, 0.0f,  15.0f, 0.0f, 0.4f,  // near-left     | \ .
        -15.0f, 0.0f, -15.0f, 0.0f, 1.0f,   // back-left  |__\.
    };

    // copy local array into the member array
    std::memcpy(this->squareVertices, squareVertices2, sizeof(squareVertices2));
}

Ground::Ground (float size) {
    GLfloat squareVertices2[] = {
        // First triangle
        -size, 0.0f, -size, 0.0f, 1.0f,  // back-left  __.
        size, 0.0f,  -size, 1.0f, 1.0f,  // back-right \ |.
        size, 0.0f,   size, 1.0f, 0.4,  // near-right     \|.

        // Second triangle
        size, 0.0f,   size, 1.0f, 0.4f,  // near-right    |\  .   
        -size, 0.0f,  size, 0.0f, 0.4f,  // near-left     | \ .
        -size, 0.0f, -size, 0.0f, 1.0f,   // back-left  |__\.
    };

    // copy local array into the member array
    std::memcpy(this->squareVertices, squareVertices2, sizeof(squareVertices2));
}

void Ground::initializeGround() {
    // Create VBO and VAO
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO); // Bind VAO
    glBindBuffer(GL_ARRAY_BUFFER, VBO); // Bind VBO
      // Upload vertex data
      glBufferData(GL_ARRAY_BUFFER, sizeof(squareVertices), squareVertices, GL_STATIC_DRAW);

      // Vertex attribute setup (#, vecs needed, type, normalized?, stride, offset)
      glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void *)0);
      glEnableVertexAttribArray(0);
      
      glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void *)(3 * sizeof(float)));
    //   glVertexAttrib2f(1, -0.1f, 0.0f); // Set default tex coords, will be used to disable texturing if its unchanged
    glEnableVertexAttribArray(1);


    // Unbind
    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void Ground::drawGround() {
    glBindVertexArray(VAO);
        glDrawArrays(GL_TRIANGLES, 0, 6);
    glBindVertexArray(0);
}