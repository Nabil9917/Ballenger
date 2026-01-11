#include "Ball.h"
#include <GLFW/glfw3.h>      
#include <cmath>             
#include <algorithm>         
#include <iostream>          

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// -----------------------------------------------------------------------------
// Constructor: Initialize position, velocities, and state flags.
// -----------------------------------------------------------------------------
BallController::BallController()
{
    position = Vector(0, 10, 0);
    ballVelocity = Vector(0, 0, 0);  

    moveDir = Vector(0, 0, 0);    
    isJumping = false;
    isGrounded = false;
}


void BallController::setModel(BaseModel* model)
{
    pBallModel = model;
}

BaseModel* BallController::getModel() const
{
    return pBallModel;
}

void BallController::setPosition(const Vector& pos)
{
    position = pos;
}

Vector BallController::getPosition() const
{
    return position;
}

void BallController::setRespawnPosition(const Vector& pos)
{
    respawnPosition = pos;
}


void BallController::update(float dtime, Terrain* pTerrain, LavaModel* pLava,
    GLFWwindow* pWindow, float cameraYaw)
{
    if (!pTerrain || !pWindow)
        return;

    // Process user input to update moveDir and check for jump.
    handleInput(pWindow, dtime, cameraYaw);

    // Update physics, collisions, and apply gravity.
    applyPhysics(dtime, pTerrain, pLava);
}

// -----------------------------------------------------------------------------
// Handle Input: Reads WASD keys and jump input, adjusts movement direction.
// -----------------------------------------------------------------------------
void BallController::handleInput(GLFWwindow* pWindow, float dtime, float cameraYaw)
{
    // Reset the movement direction each frame.
    moveDir = Vector(0, 0, 0);

    // Compute forward and right vectors based on the current camera yaw.
    float yawRad = cameraYaw * (float)M_PI / 180.0f;
    Vector forwardDir(std::cos(yawRad), 0, std::sin(yawRad));
    // Right vector is 90° to the right of forward.
    Vector rightDir(-forwardDir.Z, 0, forwardDir.X);

    // Read WASD keys and update moveDir.
    if (glfwGetKey(pWindow, GLFW_KEY_W) == GLFW_PRESS)
        moveDir -= forwardDir;
    if (glfwGetKey(pWindow, GLFW_KEY_S) == GLFW_PRESS)
        moveDir += forwardDir;
    if (glfwGetKey(pWindow, GLFW_KEY_A) == GLFW_PRESS)
        moveDir += rightDir;
    if (glfwGetKey(pWindow, GLFW_KEY_D) == GLFW_PRESS)
        moveDir -= rightDir;

    // Normalize the move direction to maintain consistent speed.
    if (moveDir.length() > 0)
        moveDir.normalize();
   
    if (glfwGetKey(pWindow, GLFW_KEY_SPACE) == GLFW_PRESS && isGrounded && !isJumping)
    {
        ballVelocity.Y = jumpForce; 
        isJumping = true;
        isGrounded = false;
    }
}

// -----------------------------------------------------------------------------
// Apply Physics: Update velocities, position, perform collision checks,
// apply slope adjustments, and compute rolling rotation.
// -----------------------------------------------------------------------------
void BallController::applyPhysics(float dtime, Terrain* pTerrain, LavaModel* pLava)
{
 
    Vector newPosition = position + moveDir * baseSpeed * dtime;

    // Terrainhöhen um die Kugel herum prüfen
    float terrainHeight1 = pTerrain->getHeightAt(newPosition.X + ballRadius, newPosition.Z);
    float terrainHeight2 = pTerrain->getHeightAt(newPosition.X - ballRadius, newPosition.Z);
    float terrainHeight3 = pTerrain->getHeightAt(newPosition.X, newPosition.Z + ballRadius);
    float terrainHeight4 = pTerrain->getHeightAt(newPosition.X, newPosition.Z - ballRadius);
    float maxTerrainHeight = std::max({ terrainHeight1, terrainHeight2, terrainHeight3, terrainHeight4 });


    // === Neigungswinkel berechnen ===
    Vector terrainNormal = pTerrain->getNormalAt(newPosition.X, newPosition.Z);
    float slopeAngle = acos(terrainNormal.Y) * (180.0f / M_PI); // Winkel in Grad

    // === Prüfen, ob die Bewegung bergauf oder bergab ist ===
    float uphillCheck = moveDir.dot(-terrainNormal);

    // === Geschwindigkeit basierend auf Neigung anpassen ===
    float slopeFactor = 1.0f;
    if (!isJumping) {
        if (uphillCheck > 0) { // Bergauf
            if (slopeAngle <= 45.0f) {
                slopeFactor = 1.0f; 
            }
            else if (slopeAngle <= 70.0f) {
                slopeFactor = 1.0f - ((slopeAngle - 45.0f) / 25.0f); 
            }
            else {
                slopeFactor = 0.0f;
            }
        }
        else { // Bergab
            slopeFactor = 1.0f; 
        }
    }

    float adjustedSpeed = baseSpeed * (isJumping ? 1.0f : slopeFactor);

    // === Bewegung abhängig von Steigung ===
    if (slopeFactor > 0.0f || uphillCheck <= 0.0f) 
    {
        position += moveDir * adjustedSpeed * dtime;
    }


    // === Physik: Gravitation ===
    ballVelocity.Y += gravity * dtime;
    position += ballVelocity * dtime;

    // === Kugel auf Terrain halten ===
    if (position.Y < maxTerrainHeight + ballRadius)
    {
        position.Y = maxTerrainHeight + ballRadius;
        ballVelocity.Y = 0;
        isJumping = false;  
        isGrounded = true;  
    }
    else
    {
        isGrounded = false;
    }


    if (position.Y < pLava->getPosition().Y + 0.2f)
    {
        std::cout << "Game Over! Die Kugel ist in die Lava gefallen." << std::endl;
        // Respawn at the latest checkpoint
        position = respawnPosition;
        ballVelocity = Vector(0, 0, 0);
    }


    // === Kugelrotation ===
    static float totalRotation = 0.0f;
    if (moveDir.length() > 0)
    {
        float rotationSpeed = adjustedSpeed * rotationSpeedFactor;
        Vector rotationAxis = moveDir.cross(Vector(0, 1, 0));
        float rotationAngle = rotationSpeed * dtime;
        totalRotation += rotationAngle;

        Matrix rotationMatrix;
        rotationMatrix.rotationAxis(rotationAxis, totalRotation);

        Matrix ballTransform;
        ballTransform.translation(position.X, position.Y, position.Z);
        ballTransform *= rotationMatrix;
        ballTransform *= Matrix().scale(0.1f, 0.1f, 0.1f);

        pBallModel->transform(ballTransform);
    }
    else
    {
        Matrix ballTransform;
        ballTransform.translation(position.X, position.Y, position.Z);
        ballTransform *= Matrix().scale(0.1f, 0.1f, 0.1f);

        pBallModel->transform(ballTransform);
    }
}

