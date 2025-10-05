#undef GLFW_DLL
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <stdio.h>
#include <string.h>

#include <cmath>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <iostream>
#include <string>
#include <vector>

#include "Libs/Mesh.h"
#include "Libs/Shader.h"
#include "Libs/Window.h"
#include "Libs/stb_image.h"

const GLint WIDTH = 800, HEIGHT = 600;

Window mainWindow;
std::vector<Mesh*> meshList;
std::vector<Shader*> shaderList;

Mesh* light;

float yaw = -90.0f, pitch = 0.0f;

// Vertex Shader
static const char* vShader = "Shaders/shader.vert";

// Fragment Shader
static const char* fShader = "Shaders/shader.frag";

// Light Vertex Shader
static const char* lightVShader = "Shaders/lightShader.vert";

// Light Fragment Shader
static const char* lightFShader = "Shaders/lightShader.frag";

void CreateTriangle() {
    GLfloat vertices[] =
        {
            // x      y      z  // texture
            -1.0f, -1.0f, 0.0f, 0.0f, 0.0f,
            0.0f, -1.0f, 1.0f, 0.5f, 0.0f,
            1.0f, -1.0f, 0.0f, 1.0f, 0.0f,
            0.0f, 1.0f, 0.0f, 0.5f, 1.0f};

    unsigned int indices[] =
        {
            0, 3, 1,
            1, 3, 2,
            2, 3, 0,
            0, 1, 2};

    Mesh* obj1 = new Mesh();
    obj1->CreateMesh(vertices, indices, 20, 12);
    for (int i = 0; i < 10; i++) {
        meshList.push_back(obj1);
    }
}

void CreateShaders() {
    Shader* shader1 = new Shader();
    shader1->CreateFromFiles(vShader, fShader);
    shaderList.push_back(shader1);

    Shader* shader2 = new Shader();
    shader2->CreateFromFiles(lightVShader, lightFShader);
    shaderList.push_back(shader2);
}

void CreateOBJ() {
    Mesh* obj1 = new Mesh();
    // bool loaded = obj1->CreateMeshFromOBJ("Models/test.obj");
    // bool loaded = obj1->CreateMeshFromOBJ("Models/cube.obj");
    bool loaded = obj1->CreateMeshFromOBJ("Models/suzanne.obj");

    if (loaded) {
        for (int i = 0; i < 10; i++) {
            meshList.push_back(obj1);
        }

    } else {
        std::cout << "OBJ failed to load" << std::endl;
    }

    light = new Mesh();
    // bool loaded = obj1->CreateMeshFromOBJ("Models/test.obj");
    loaded = light->CreateMeshFromOBJ("Models/cube.obj");
    // bool loaded = obj1->CreateMeshFromOBJ("Models/suzanne.obj");

    if (!loaded) {
        std::cout << "OBJ failed to load" << std::endl;
    }
}

void loadTexture(const char* filePath, unsigned int& textureID) {
    /* Load image */
    // unsigned int textureID;
    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_2D, textureID);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    int width, height, nrChannels;
    unsigned char* data = stbi_load(filePath, &width, &height, &nrChannels, 0);

    if (!data) {
        std::cout << "Failed to load texture" << std::endl;
    } else {
        GLenum format = GL_RGB;
        if (nrChannels == 1)
            format = GL_RED;
        else if (nrChannels == 3)
            format = GL_RGB;
        else if (nrChannels == 4)
            format = GL_RGBA;

        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
        glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
        stbi_image_free(data);
        glGenerateMipmap(GL_TEXTURE_2D);
    }
}

void checkMouse() {
    double mouseX, mouseY;

    glfwGetCursorPos(mainWindow.getWindow(), &mouseX, &mouseY);

    static float lastX = mouseX;
    static float lastY = mouseY;

    float xOffSet = mouseX - lastX;
    float yOffSet = mouseY - lastY;

    lastX = mouseX;
    lastY = mouseY;

    float sensitivity = 0.1f;
    xOffSet *= sensitivity;
    yOffSet *= sensitivity;

    yaw += xOffSet;
    pitch -= yOffSet;

    if (pitch > 89.0f) {
        pitch = 89.0f;
    }
    if (pitch < -89.0f) {
        pitch = -89.0f;
    }
}

void changeDirection(const glm::vec3& up, glm::vec3& cameraDirection, glm::vec3& cameraRight, glm::vec3& cameraUp) {
    glm::vec3 direction;
    direction.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
    direction.y = sin(glm::radians(pitch));
    direction.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
    cameraDirection = glm::normalize(direction);

    cameraRight = glm::normalize(glm::cross(cameraDirection, up));
    cameraUp = glm::normalize(glm::cross(cameraRight, cameraDirection));
}

void changePos(const float deltaTime, const glm::vec3& cameraDirection, const glm::vec3& cameraRight, glm::vec3& cameraPos) {
    if (glfwGetKey(mainWindow.getWindow(), GLFW_KEY_W) == GLFW_PRESS) {
        cameraPos += cameraDirection * 5.0f * deltaTime;
    }
    if (glfwGetKey(mainWindow.getWindow(), GLFW_KEY_S) == GLFW_PRESS) {
        cameraPos -= cameraDirection * 5.0f * deltaTime;
    }
    if (glfwGetKey(mainWindow.getWindow(), GLFW_KEY_D) == GLFW_PRESS) {
        cameraPos += cameraRight * 5.0f * deltaTime;
    }
    if (glfwGetKey(mainWindow.getWindow(), GLFW_KEY_A) == GLFW_PRESS) {
        cameraPos -= cameraRight * 5.0f * deltaTime;
    }
}

int main() {
    mainWindow = Window(WIDTH, HEIGHT, 3, 3);
    mainWindow.initialise();

    // CreateTriangle();
    CreateOBJ();
    CreateShaders();

    /* Time related variable */
    float deltaTime = 0.0f;
    float lastTime = 0.0f;

    /* Camera position */
    glm::vec3 cameraPos = glm::vec3(1.0f, 0.5f, 2.0f);
    glm::vec3 cameraTarget = glm::vec3(0.0f, -0.3f, -1.0f);
    glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f);

    glm::vec3 cameraDirection = glm::normalize(cameraTarget - cameraPos);
    glm::vec3 cameraRight = glm::normalize(glm::cross(cameraDirection, up));
    glm::vec3 cameraUp = glm::normalize(glm::cross(cameraRight, cameraDirection));

    GLuint uniformModel = 0, uniformView = 0, uniformProjection = 0;

    unsigned int texture1ID;
    // unsigned int texture2ID;

    // loadTexture("Textures/cloth.jpg", texture1ID);
    loadTexture("Textures/uvmap.png", texture1ID);
    // loadTexture("Textures/paper.png", texture2ID);

    glm::mat4 projection = glm::perspective(45.0f, (GLfloat)mainWindow.getBufferWidth() / (GLfloat)mainWindow.getBufferHeight(), 0.1f, 100.0f);
    // glm::mat4 projection = glm::ortho(-4.0f, 4.0f, -3.0f, 3.0f, 0.1f, 100.0f);

    /* Light position, Light colour, Light strength, Shininess */
    glm::vec3 lightColour = glm::vec3(1.0f, 1.0f, 1.0f);
    glm::vec3 lightPos = glm::vec3(-10.0f, 0.0f, 10.0f);
    GLfloat ambientStrength = 0.05f;
    GLfloat diffuseStrength = 0.8f;
    GLfloat specularStrength = 0.8f;
    GLfloat shininess = 3600.0f;

    // Loop until window closed
    while (!mainWindow.getShouldClose()) {
        /* Elapsed time */
        float currentTime = static_cast<float>(glfwGetTime());
        deltaTime = currentTime - lastTime;
        lastTime = currentTime;

        // Get + Handle user input events
        glfwPollEvents();

        /* Change Euler angle */
        checkMouse();

        /* Change direction vector */
        changeDirection(up, cameraDirection, cameraRight, cameraUp);

        /* Change camera's position */
        changePos(deltaTime, cameraDirection, cameraRight, cameraPos);

        // Clear window
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // draw here
        shaderList[0]->UseShader();
        uniformModel = shaderList[0]->GetUniformLocation("model");
        uniformView = shaderList[0]->GetUniformLocation("view");
        uniformProjection = shaderList[0]->GetUniformLocation("projection");

        glm::mat4 view(1.0f);

        view = glm::lookAt(cameraPos, cameraPos + cameraDirection, cameraUp);

        glm::vec3 pyramidPositions[] =
            {
                glm::vec3(0.0f, 0.0f, -2.5f),
                glm::vec3(2.0f, 5.0f, -15.0f),
                glm::vec3(-1.5f, -2.2f, -2.5f),
                glm::vec3(-3.8f, -2.0f, -12.3f),
                glm::vec3(2.4f, -0.4f, -3.5f),
                glm::vec3(-1.7f, 3.0f, -7.5f),
                glm::vec3(1.3f, -2.0f, -2.5f),
                glm::vec3(1.5f, 2.0f, -2.5f),
                glm::vec3(1.5f, 0.2f, -1.5f),
                glm::vec3(-1.3f, 1.0f, -1.5f)};

        lightPos.x = 1.0f + sin(glfwGetTime()) * 2.0f;
        lightPos.y = sin(glfwGetTime() / 2.0f) * 1.0f;
        lightPos.z = 0.0f;

        // Object
        for (int i = 0; i < 10; i++) {
            glm::mat4 model(1.0f);
            model = glm::translate(model, pyramidPositions[i]);
            model = glm::rotate(model, glm::radians(2.0f * i), glm::vec3(1.0f, 0.3f, 0.5f));
            model = glm::scale(model, glm::vec3(0.8f, 0.8f, 1.0f));

            glUniformMatrix4fv(uniformModel, 1, GL_FALSE, glm::value_ptr(model));
            glUniformMatrix4fv(uniformView, 1, GL_FALSE, glm::value_ptr(view));
            glUniformMatrix4fv(uniformProjection, 1, GL_FALSE, glm::value_ptr(projection));

            glUniform1f(shaderList[0]->GetUniformLocation("ambientStrength"), ambientStrength);
            glUniform1f(shaderList[0]->GetUniformLocation("diffuseStrength"), diffuseStrength);
            glUniform1f(shaderList[0]->GetUniformLocation("specularStrength"), specularStrength);
            glUniform1f(shaderList[0]->GetUniformLocation("shininess"), shininess);

            glUniform3fv(shaderList[0]->GetUniformLocation("lightColour"), 1, glm::value_ptr(lightColour));
            glUniform3fv(shaderList[0]->GetUniformLocation("lightPos"), 1, glm::value_ptr(lightPos));
            glUniform3fv(shaderList[0]->GetUniformLocation("viewPos"), 1, glm::value_ptr(cameraPos));

            GLint uniformTexture1 = shaderList[0]->GetUniformLocation("texture1");
            glUniform1i(uniformTexture1, 0);
            glActiveTexture(GL_TEXTURE0);
            glBindTexture(GL_TEXTURE_2D, texture1ID);

            // GLint uniformTexture2 = shaderList[0]->GetUniformLocation("texture2");
            // glUniform1i(uniformTexture2, 1);
            // glActiveTexture(GL_TEXTURE1);
            // glBindTexture(GL_TEXTURE_2D, texture2ID);

            meshList[i]->RenderMesh();
        }

        // light mesh render
        shaderList[1]->UseShader();
        uniformModel = shaderList[1]->GetUniformLocation("model");
        uniformView = shaderList[1]->GetUniformLocation("view");
        uniformProjection = shaderList[1]->GetUniformLocation("projection");

        glm::mat4 model(1.0f);
        model = glm::translate(model, lightPos);
        model = glm::scale(model, glm::vec3(0.2f, 0.2f, 0.2f));

        glUniformMatrix4fv(uniformModel, 1, GL_FALSE, glm::value_ptr(model));
        glUniformMatrix4fv(uniformView, 1, GL_FALSE, glm::value_ptr(view));
        glUniformMatrix4fv(uniformProjection, 1, GL_FALSE, glm::value_ptr(projection));
        glUniform3fv(shaderList[1]->GetUniformLocation("lightColour"), 1, glm::value_ptr(lightColour));

        light->RenderMesh();

        glUseProgram(0);
        // end draw

        mainWindow.swapBuffers();
    }

    return 0;
}
