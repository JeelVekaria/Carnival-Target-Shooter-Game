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
    // Parameters for grid
    int N = 10; // number of quads across
    int M = 10; // number of quads down
    float size = 30.0f; // total ground span
    float dx = size / N;
    float dz = size / M;

    std::vector<float> vertices;

    // Build grid of quads
    for (int j = 0; j < M; j++) {
        for (int i = 0; i < N; i++) {
            // positions of the quad corners
            float x0 = -size/2 + i*dx;
            float z0 = -size/2 + j*dz;
            float x1 = x0 + dx;
            float z1 = z0 + dz;

            // texture coords (divide by grid size!)
            float u0 = (float)i / N;
            float v0 = (float)j / M;
            float u1 = (float)(i+1) / N;
            float v1 = (float)(j+1) / M;

            // two triangles per quad
            // triangle1
            vertices.insert(vertices.end(), {x0,0,z0, u0,v0});
            vertices.insert(vertices.end(), {x1,0,z0, u1,v0});
            vertices.insert(vertices.end(), {x1,0,z1, u1,v1});
            // triangle2
            vertices.insert(vertices.end(), {x1,0,z1, u1,v1});
            vertices.insert(vertices.end(), {x0,0,z1, u0,v1});
            vertices.insert(vertices.end(), {x0,0,z0, u0,v0});
        }
    }

    vertexCount = vertices.size() / 5; // 3 pos + 2 tex per vertex

    // Create VBO and VAO
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO); // Bind VAO
    glBindBuffer(GL_ARRAY_BUFFER, VBO); // Bind VBO

    // Upload vertex data
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);

    // Vertex attribute setup (#, vecs needed, type, normalized?, stride, offset)
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void *)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void *)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    // Unbind
    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void Ground::drawGround() {
    glBindVertexArray(VAO);
    glDrawArrays(GL_TRIANGLES, 0, vertexCount);
    glBindVertexArray(0);
}
