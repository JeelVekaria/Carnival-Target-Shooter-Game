#include <string>
#include <iostream>
#include <fstream>
#include <vector>
#include <ctime>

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
#include "Gun.h"


Gun::Gun() {
    GLfloat gunVerticies[] = {
    // --- Handle (vertical block) ---
    // Front face
    -0.3f, -1.0f,  0.2f, 0.0f, 0.0f,
     0.3f, -1.0f,  0.2f, 1.0f, 0.0f,
     0.3f,  0.0f,  0.2f, 1.0f, 1.0f,

     0.3f,  0.0f,  0.2f, 1.0f, 1.0f,
    -0.3f,  0.0f,  0.2f, 0.0f, 1.0f,
    -0.3f, -1.0f,  0.2f, 0.0f, 0.0f,

    // Back face
    -0.3f, -1.0f, -0.2f, 0.0f, 0.0f,
     0.3f, -1.0f, -0.2f, 1.0f, 0.0f,
     0.3f,  0.0f, -0.2f, 1.0f, 1.0f,

     0.3f,  0.0f, -0.2f, 1.0f, 1.0f,
    -0.3f,  0.0f, -0.2f, 0.0f, 1.0f,
    -0.3f, -1.0f, -0.2f, 0.0f, 0.0f,

    // --- Body (main block above handle) ---
    // Front face
    -0.6f,  0.0f,  0.3f, 0.0f, 0.0f,
     0.6f,  0.0f,  0.3f, 1.0f, 0.0f,
     0.6f,  0.5f,  0.3f, 1.0f, 1.0f,

     0.6f,  0.5f,  0.3f, 1.0f, 1.0f,
    -0.6f,  0.5f,  0.3f, 0.0f, 1.0f,
    -0.6f,  0.0f,  0.3f, 0.0f, 0.0f,

    // Back face
    -0.6f,  0.0f, -0.3f, 0.0f, 0.0f,
     0.6f,  0.0f, -0.3f, 1.0f, 0.0f,
     0.6f,  0.5f, -0.3f, 1.0f, 1.0f,

     0.6f,  0.5f, -0.3f, 1.0f, 1.0f,
    -0.6f,  0.5f, -0.3f, 0.0f, 1.0f,
    -0.6f,  0.0f, -0.3f, 0.0f, 0.0f,

    // --- Barrel (thin block extending forward) ---
    // Front face
    -0.15f,  0.2f, -0.3f, 0.0f, 0.0f,
     0.15f,  0.2f, -0.3f, 1.0f, 0.0f,
     0.15f,  0.2f, -1.5f, 1.0f, 1.0f,

     0.15f,  0.2f, -1.5f, 1.0f, 1.0f,
    -0.15f,  0.2f, -1.5f, 0.0f, 1.0f,
    -0.15f,  0.2f, -0.3f, 0.0f, 0.0f,

    // Back face
    -0.15f, -0.2f, -0.3f, 0.0f, 0.0f,
     0.15f, -0.2f, -0.3f, 1.0f, 0.0f,
     0.15f, -0.2f, -1.5f, 1.0f, 1.0f,

     0.15f, -0.2f, -1.5f, 1.0f, 1.0f,
    -0.15f, -0.2f, -1.5f, 0.0f, 1.0f,
    -0.15f, -0.2f, -0.3f, 0.0f, 0.0f,
    };
    
    // copy local array into the member array
    // Create VBO and VAO
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO); // Bind VAO
    glBindBuffer(GL_ARRAY_BUFFER, VBO); // Bind VBO
      // Upload vertex data
      glBufferData(GL_ARRAY_BUFFER, sizeof(gunVerticies), gunVerticies, GL_STATIC_DRAW);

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

void Gun::drawGun() {
    glBindVertexArray(VAO);
        glDrawArrays(GL_TRIANGLES, 0, 90);
    glBindVertexArray(0);
}

// void Gun::setShaderTexture(Shaders shaders, Textures texture) {
//     this->shaders = shaders;
//     this->texture = texture;
// }
