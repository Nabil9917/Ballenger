#ifndef BALL_H
#define BALL_H

#include "Vector.h"         
#include "Terrain.h"       
#include "LavaModel.h"      
#include "Matrix.h"         

class GLFWwindow;           
class BaseModel;            

//
// BallController Class
//
// This class encapsulates the physics and collision logic for the ball in the game.
// It handles user input (WASD for movement, SPACE for jumping),
// gravity to update the ball's position, and performs fine-grained
// collision detection against the terrain's height map. It also handles the rolling
// rotation of the ball for visual effect.
// 
class BallController
{
public:
    BallController();

    void setModel(BaseModel* model);
    BaseModel* getModel() const;
    void setPosition(const Vector& pos);
    Vector getPosition() const;
    void setRespawnPosition(const Vector& pos);
    void update(float dtime, Terrain* pTerrain, LavaModel* pLava,
        GLFWwindow* pWindow, float cameraYaw);

private:
    void handleInput(GLFWwindow* pWindow, float dtime, float cameraYaw);
    void applyPhysics(float dtime, Terrain* pTerrain, LavaModel* pLava);
 
    BaseModel* pBallModel = nullptr;  

    // Ball's position and velocity:
    Vector position;        
    Vector ballVelocity;    
    Vector velocityXZ;      

    Vector moveDir;      

    // State flags.
    bool isJumping = false; 
    bool isGrounded = false; 

    // Tweakable physics parameters.
    float ballRadius = 0.2f;          
    float baseSpeed = 5.0f;         
    float rotationSpeedFactor = 10.0f;  
    float gravity = -9.81f;        
    float jumpForce = 6.0f;         

    float totalRotation = 0.0f;
    Vector respawnPosition = Vector(0, 10, 0);
};

#endif
