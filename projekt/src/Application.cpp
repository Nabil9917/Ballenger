//
//  Application.cpp
//  ogl4
//
//  Created by Philipp Lensing on 16.09.16.
//  Updated for improved functionality, error-freedom, and readability.
//  Copyright © 2016 Philipp Lensing. All rights reserved.
//

#include "Application.h"

#ifdef WIN32
#include <GL/glew.h>
#include <glfw/glfw3.h>
#define _USE_MATH_DEFINES
#include <math.h>
#else
#define GLFW_INCLUDE_GLCOREARB
#define GLFW_INCLUDE_GLEXT
#include <glfw/glfw3.h>
#endif

#include <iostream>
#include <cassert>
#include <algorithm>

#include "triangleboxmodel.h"
#include "model.h"
#include "Texture.h"
#include "terrainshader.h"
#include "rgbimage.h"
#include "LavaModel.h"

#ifdef WIN32
#define ASSET_DIRECTORY "../../assets/"
#else
#define ASSET_DIRECTORY "../assets/"
#endif


Application::Application(GLFWwindow* pWin)
    : pWindow(pWin)
    , Cam(pWin)
{
    initSkybox();
    initTerrain();
    initLava();
    initBall();
    initCheckpoints();
}

Application::~Application()
{
    end();
}

// ---------------------------------------------------
// Scene Initialization Functions
// ---------------------------------------------------

/// Initializes the skybox model.
void Application::initSkybox()
{
    BaseModel* pModel = new Model(ASSET_DIRECTORY "skybox.obj", false);
    pModel->transform(Matrix().scale(50, 50, 50));
    pModel->shader(new PhongShader(), true);
    Models.push_back(pModel);
}

/// Initializes the terrain and its shader.
void Application::initTerrain()
{
    pTerrain = new Terrain();
    TerrainShader* pTerrainShader = new TerrainShader(ASSET_DIRECTORY);
    pTerrainShader->diffuseTexture(Texture::LoadShared(ASSET_DIRECTORY "grass2.bmp"));

    pTerrain->shader(pTerrainShader, true);
    pTerrain->load(
        ASSET_DIRECTORY "heightmapp.bmp",
        ASSET_DIRECTORY "grass2.bmp",
        ASSET_DIRECTORY "rock.png",
        ASSET_DIRECTORY "mixMapp.bmp"
    );
    pTerrain->width(150);
    pTerrain->depth(150);
    pTerrain->height(15);
    Models.push_back(pTerrain);

    //MixMapp generat with SobelFilter
    /*char* heightMapFile = ASSET_DIRECTORY "heightmapp.bmp";
    Texture texture;
    texture.load(heightMapFile);
    const RGBImage* src = texture.getRGBImage();
    RGBImage dst(src->width(), src->height());
    RGBImage::SobelFilter(dst, *src, 10.f);
    dst.saveToDisk(ASSET_DIRECTORY "mixMapp.bmp");*/


}

/// Initializes the lava model.
void Application::initLava()
{
    pLava = new LavaModel(150.0f, 150.0f);
    pLava->setPosition(Vector(0, 1.0f, 0));
    Models.push_back(pLava);
}

///Initializes the ball model and its controller.
void Application::initBall()
{
    pBallController = new BallController();

    Model* pBallModel = new Model(ASSET_DIRECTORY "ballNew.obj", false);
    pBallModel->shader(new PhongShader(), true);

    pBallController->setModel(pBallModel);
    pBallController->setPosition(Vector(0, 10, 0));
    Models.push_back(pBallModel);
}

/// Initializes scene checkpoints.
void Application::initCheckpoints()
{
    std::vector<Vector> checkpointPositions = {
        Vector(40.1059f,   12.8461f,   7.71195f),
        Vector(54.2623f,   15.1960f,  -54.3957f),
        Vector(-37.0331f,  12.0826f,  -51.2567f),
        Vector(-30.1540f,  12.0783f,  -38.4891f),
        Vector(-53.6449f,   3.3177f,   63.6113f),
        Vector(-35.6793f,   3.3156f,   51.0951f)
    };
    std::vector<Color> checkpointColors = {
     Color(0.5f, 0.0f, 1.0f),  // Lila
     Color(0.0f, 0.8f, 1.0f),  // Blau
     Color(0.0f, 1.0f, 0.0f),  // Grün
     Color(1.0f, 1.0f, 0.0f),  // Gelb
     Color(1.0f, 0.5f, 0.0f),  // Orange
     Color(1.0f, 0.0f, 0.5f)   // Pink
    };

    for (size_t i = 0; i < checkpointPositions.size(); ++i)
    {
        Checkpoint cp;
        cp.position = checkpointPositions[i];
        cp.activated = false;

        //  Checkpoint-Säule
        cp.model = new TriangleBoxModel();

        Matrix cpTransform;
        cpTransform.translation(cp.position.X, cp.position.Y, cp.position.Z);
        cpTransform *= Matrix().scale(0.5f, 10.0f, 0.5f); // Hohe schmale Säule
        cp.model->transform(cpTransform);

        
        PhongShader* cpShader = new PhongShader();
        cpShader->diffuseColor(checkpointColors[i]);  
        cp.model->shader(cpShader, true);

        Models.push_back(cp.model);
        checkpoints.push_back(cp);
    }
}

// ---------------------------------------------------
// Lifecycle Methods
// ---------------------------------------------------

void Application::start()
{
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    cameraPos = Vector(0, 10, 0);
}

void Application::update(float dtime)
{
    if (!pTerrain || !pBallController)
        return;

    Cam.update(); 

    updateBall(dtime);
    updateLava(dtime);
    updateCamera(dtime);
    updateTerrainShaderLighting();
    updateCheckpoints();
    handleESCtoExit();
}


void Application::draw()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    for (ModelList::iterator it = Models.begin(); it != Models.end(); ++it)
    {
        (*it)->draw(Cam);
    }

    GLenum error = glGetError();
    assert(error == 0);
}

void Application::end()
{
    for (ModelList::iterator it = Models.begin(); it != Models.end(); ++it)
        delete (*it);
    Models.clear();

    if (pBallController)
    {
        delete pBallController;
        pBallController = nullptr;
    }
}

// ---------------------------------------------------
// Private Update Helpers
// ---------------------------------------------------


void Application::updateBall(float dtime)
{
    pBallController->setRespawnPosition(respawnPosition); // Set respawn position
    float currentYaw = cameraYaw;
    pBallController->update(dtime, pTerrain, pLava, pWindow, currentYaw);
}

void Application::updateLava(float dtime)
{
    if (pLava)
        pLava->update(dtime);
}

void Application::updateCamera(float dtime)
{
    glfwSetInputMode(pWindow, GLFW_CURSOR, GLFW_CURSOR_DISABLED); // Hide cursor

    double mouseX, mouseY;
    glfwGetCursorPos(pWindow, &mouseX, &mouseY);

    int windowWidth, windowHeight;
    glfwGetWindowSize(pWindow, &windowWidth, &windowHeight);

    double centerX = windowWidth / 2.0;
    double centerY = windowHeight / 2.0;

    // Center mouse on first move
    if (firstMouseMove)
    {
        lastMouseX = centerX;
        firstMouseMove = false;
        glfwSetCursorPos(pWindow, centerX, centerY);
    }

    float mouseSensitivity = 0.2f;
    float deltaX = static_cast<float>(mouseX - lastMouseX);
    lastMouseX = centerX;

    // Smooth camera rotation
    targetYaw -= deltaX * mouseSensitivity;
    float yawDiff = targetYaw - cameraYaw;
    cameraYaw += yawDiff * rotationSmoothFactor * dtime;

    glfwSetCursorPos(pWindow, centerX, centerY); // Reset cursor position

    // Calculate desired camera position behind the ball
    Vector ballPos = pBallController->getPosition();
    float camDistance = 2.0f;
    float camHeight = 1.0f;
    Vector desiredCamPos;
    desiredCamPos.X = ballPos.X + camDistance * cos(cameraYaw * M_PI / 180.0f);
    desiredCamPos.Y = ballPos.Y + camHeight;
    desiredCamPos.Z = ballPos.Z + camDistance * sin(cameraYaw * M_PI / 180.0f);

    // Smooth camera movement
    float smoothingFactor = 5.0f * dtime;
    Vector nextCamPos;
    nextCamPos.X = Cam.position().X * (1.0f - smoothingFactor) + desiredCamPos.X * smoothingFactor;
    nextCamPos.Z = Cam.position().Z * (1.0f - smoothingFactor) + desiredCamPos.Z * smoothingFactor;

    // Keep camera above terrain
    float terrainHeight = pTerrain->getHeightAt(nextCamPos.X, nextCamPos.Z);
    nextCamPos.Y = std::max(desiredCamPos.Y, terrainHeight + 0.5f);

    Cam.setPosition(nextCamPos);
    Cam.setTarget(ballPos);
}

/// Updates terrain lighting based on lava position
void Application::updateTerrainShaderLighting()
{
    if (!pTerrain || !pTerrain->shader() || !pLava)
        return;

    TerrainShader* terrainShader = dynamic_cast<TerrainShader*>(pTerrain->shader());
    if (terrainShader) {
        Vector lavaPos = pLava->getPosition();
        Vector lavaLightColor(1.5f, 0.1f, 0.1f); // Glowing lava light color
        float lavaIntensity = clamp((lavaPos.Y - 0.5f) * 0.8f, 0.0f, 1.0f); // Calculate intensity

        terrainShader->setLavaLightPos(lavaPos);
        terrainShader->setLavaLightColor(lavaLightColor);
        terrainShader->setLavaIntensity(lavaIntensity);
        terrainShader->setLavaHeight(lavaPos.Y);
    }
}

/// Checks checkpoint collision
void Application::updateCheckpoints()
{
    Vector ballPos = pBallController->getPosition();
    float checkpointCollisionRadius = 0.5f;

    for (size_t i = 0; i < checkpoints.size(); ++i)
    {
        float dist = (ballPos - checkpoints[i].position).length();
        if (dist < checkpointCollisionRadius)
        {
            respawnPosition = checkpoints[i].position; // Set new respawn point

            if (!checkpoints[i].activated)
            {
                checkpoints[i].activated = true; // Activate checkpoint

                // Change checkpoint color to red
                if (PhongShader* cpShader = dynamic_cast<PhongShader*>(checkpoints[i].model->shader()))
                {
                    cpShader->diffuseColor(Color(1.0f, 0.0f, 0.0f));
                }
            }
        }
    }
}

/// ESC key exits the game
void Application::handleESCtoExit()
{
    if (glfwGetKey(pWindow, GLFW_KEY_ESCAPE) == GLFW_PRESS)
    {
        glfwSetInputMode(pWindow, GLFW_CURSOR, GLFW_CURSOR_NORMAL); // Show cursor
        glfwSetWindowShouldClose(pWindow, true); // Close window
    }
}

