#include <string>
#include <iostream>
#include <fstream>
#include <vector>
#include <ctime>
#include <array>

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
#include "SphereMesh.h"

void SphereMesh::populateVerticies() {
    for (int i = 0; i < stacks; i++) {
        float phi0 = 3.141592 * i / stacks;        // latitude start
        float phi1 = 3.141592 * (i + 1) / stacks;  // latitude end

        for (int j = 0; j < slices; j++) {
            float theta0 = 2.0f * 3.141592 * j / slices;        // longitude start
            float theta1 = 2.0f * 3.141592 * (j + 1) / slices;  // longitude end

            // --- Four corners of the quad ---
            float x00 = radius * sin(phi0) * cos(theta0);
            float y00 = radius * cos(phi0);
            float z00 = radius * sin(phi0) * sin(theta0);

            float x01 = radius * sin(phi0) * cos(theta1);
            float y01 = radius * cos(phi0);
            float z01 = radius * sin(phi0) * sin(theta1);

            float x10 = radius * sin(phi1) * cos(theta0);
            float y10 = radius * cos(phi1);
            float z10 = radius * sin(phi1) * sin(theta0);

            float x11 = radius * sin(phi1) * cos(theta1);
            float y11 = radius * cos(phi1);
            float z11 = radius * sin(phi1) * sin(theta1);


            // Triangle 1
            vertices.insert(vertices.end(), {x00,y00,z00, color.x, color.y, color.z});
            vertices.insert(vertices.end(), {x10,y10,z10, color.x, color.y, color.z});
            vertices.insert(vertices.end(), {x11,y11,z11, color.x, color.y, color.z});

            // Triangle 2
            vertices.insert(vertices.end(), {x00,y00,z00, color.x, color.y, color.z});
            vertices.insert(vertices.end(), {x11,y11,z11, color.x, color.y, color.z});
            vertices.insert(vertices.end(), {x01,y01,z01, color.x, color.y, color.z});
        }
    }

}

void SphereMesh::addToVAO() {
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);

    // Position attribute
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);

    // Color attribute
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));

    glBindVertexArray(0);
}

SphereMesh::SphereMesh()
{
    radius = 1.0;
    stacks = 20;
    slices = 40;
    color = glm::vec3(1.0, 1.0, 0.0);

    populateVerticies();
    addToVAO();
}

void SphereMesh::drawSphereMesh() {
    glBindVertexArray(VAO);
      glDrawArrays(GL_TRIANGLES, 0, vertices.size()/3); // vertexCount = vertices.size()/3
    glBindVertexArray(0);
}

void SphereMesh::setColor(float r, float g, float b) {
    color = glm::vec3(r,g,b);
    
    clearVerticies();
    populateVerticies();
    addToVAO();
}

void SphereMesh::clearVerticies() {
    vertices.clear();
}

void SphereMesh::setRadiusStacksSlice(float radius, int stacks, int slices) {
    this->radius = radius;
    this->stacks = stacks;
    this->slices = slices;
}
