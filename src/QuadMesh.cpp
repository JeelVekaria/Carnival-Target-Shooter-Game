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
#include "QuadMesh.h"

QuadMesh::QuadMesh(float x, float y, float z) {
    GLfloat cubeVertices[] = {
        // --- Front face ---
        -x, -y,  z, 0.0f, 0.0f,  // bottom-left
         x, -y,  z, 1.0f, 0.0f,  // bottom-right
         x,  y,  z, 1.0f, 1.0f,  // top-right

         x,  y,  z, 1.0f, 1.0f,  // top-right
        -x,  y,  z, 0.0f, 1.0f,  // top-left
        -x, -y,  z, 0.0f, 0.0f,  // bottom-left

        // --- Back face ---
        -x, -y, -z, 1.0f, 0.0f,  // bottom-right
         x, -y, -z, 0.0f, 0.0f,  // bottom-left
         x,  y, -z, 0.0f, 1.0f,  // top-left

         x,  y, -z, 0.0f, 1.0f,  // top-left
        -x,  y, -z, 1.0f, 1.0f,  // top-right
        -x, -y, -z, 1.0f, 0.0f,  // bottom-right

        // --- Left face ---
        -x, -y, -z, 0.0f, 0.0f,
        -x, -y,  z, 1.0f, 0.0f,
        -x,  y,  z, 1.0f, 1.0f,

        -x,  y,  z, 1.0f, 1.0f,
        -x,  y, -z, 0.0f, 1.0f,
        -x, -y, -z, 0.0f, 0.0f,

        // --- Right face ---
         x, -y, -z, 1.0f, 0.0f,
         x, -y,  z, 0.0f, 0.0f,
         x,  y,  z, 0.0f, 1.0f,

         x,  y,  z, 0.0f, 1.0f,
         x,  y, -z, 1.0f, 1.0f,
         x, -y, -z, 1.0f, 0.0f,

        // --- Top face ---
        -x,  y, -z, 0.0f, 1.0f,
         x,  y, -z, 1.0f, 1.0f,
         x,  y,  z, 1.0f, 0.0f,

         x,  y,  z, 1.0f, 0.0f,
        -x,  y,  z, 0.0f, 0.0f,
        -x,  y, -z, 0.0f, 1.0f,

        // --- Bottom face ---
        -x, -y, -z, 0.0f, 0.0f,
         x, -y, -z, 1.0f, 0.0f,
         x, -y,  z, 1.0f, 1.0f,

         x, -y,  z, 1.0f, 1.0f,
        -x, -y,  z, 0.0f, 1.0f,
        -x, -y, -z, 0.0f, 0.0f,
    };
    
    // copy local array into the member array
    std::memcpy(this->squareVertices, cubeVertices, sizeof(cubeVertices));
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
      glVertexAttrib2f(1, -0.1f, 0.0f); // Set default tex coords, will be used to disable texturing if its unchanged
    glEnableVertexAttribArray(1);


    // Unbind
    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}
QuadMesh::QuadMesh () {
    GLfloat cubeVertices[] = {
        // --- Front face  --- 
        -1.0f, -1.0f,  1.0f, 0.0f, 0.0f,  // bottom-left
        1.0f, -1.0f,  1.0f, 1.0f, 0.0f,  // bottom-right
        1.0f,  1.0f,  1.0f, 1.0f, 1.0f,  // top-right

        1.0f,  1.0f,  1.0f, 1.0f, 1.0f,  // top-right
        -1.0f,  1.0f,  1.0f, 0.0f, 1.0f,  // top-left
        -1.0f, -1.0f,  1.0f, 0.0f, 0.0f,  // bottom-left

        // --- Back face  ---
        -1.0f, -1.0f, -1.0f, 1.0f, 0.0f,  // bottom-right
        1.0f, -1.0f, -1.0f, 0.0f, 0.0f,  // bottom-left
        1.0f,  1.0f, -1.0f, 0.0f, 1.0f,  // top-left

        1.0f,  1.0f, -1.0f, 0.0f, 1.0f,  // top-left
        -1.0f,  1.0f, -1.0f, 1.0f, 1.0f,  // top-right
        -1.0f, -1.0f, -1.0f, 1.0f, 0.0f,  // bottom-right

        // --- Left face  ---
        -1.0f, -1.0f, -1.0f, 0.0f, 0.0f,
        -1.0f, -1.0f,  1.0f, 1.0f, 0.0f,
        -1.0f,  1.0f,  1.0f, 1.0f, 1.0f,

        -1.0f,  1.0f,  1.0f, 1.0f, 1.0f,
        -1.0f,  1.0f, -1.0f, 0.0f, 1.0f,
        -1.0f, -1.0f, -1.0f, 0.0f, 0.0f,

        // --- Right face  ---
        1.0f, -1.0f, -1.0f, 1.0f, 0.0f,
        1.0f, -1.0f,  1.0f, 0.0f, 0.0f,
        1.0f,  1.0f,  1.0f, 0.0f, 1.0f,

        1.0f,  1.0f,  1.0f, 0.0f, 1.0f,
        1.0f,  1.0f, -1.0f, 1.0f, 1.0f,
        1.0f, -1.0f, -1.0f, 1.0f, 0.0f,

        // --- Top face  ---
        -1.0f,  1.0f, -1.0f, 0.0f, 1.0f,
        1.0f,  1.0f, -1.0f, 1.0f, 1.0f,
        1.0f,  1.0f,  1.0f, 1.0f, 0.0f,

        1.0f,  1.0f,  1.0f, 1.0f, 0.0f,
        -1.0f,  1.0f,  1.0f, 0.0f, 0.0f,
        -1.0f,  1.0f, -1.0f, 0.0f, 1.0f,

        // --- Bottom face  ---
        -1.0f, -1.0f, -1.0f, 0.0f, 0.0f,
        1.0f, -1.0f, -1.0f, 1.0f, 0.0f,
        1.0f, -1.0f,  1.0f, 1.0f, 1.0f,

        1.0f, -1.0f,  1.0f, 1.0f, 1.0f,
        -1.0f, -1.0f,  1.0f, 0.0f, 1.0f,
        -1.0f, -1.0f, -1.0f, 0.0f, 0.0f,
    };
    
    // copy local array into the member array
    std::memcpy(this->squareVertices, cubeVertices, sizeof(cubeVertices));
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
      glVertexAttrib2f(1, -0.1f, 0.0f); // Set default tex coords, will be used to disable texturing if its unchanged
    glEnableVertexAttribArray(1);


    // Unbind
    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void QuadMesh::drawQuadMesh() {
    glBindVertexArray(VAO);
        glDrawArrays(GL_TRIANGLES, 0, 36);
    glBindVertexArray(0);
}