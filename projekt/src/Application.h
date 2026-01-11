#ifndef APPLICATION_HPP
#define APPLICATION_HPP

#include <list>
#include <vector>
#include "camera.h"
#include "phongshader.h"
#include "basemodel.h"
#include "terrain.h"
#include "Model.h"
#include "LavaModel.h"
#include "Ball.h"

class GLFWwindow;

class Application
{
public:
    // A list of pointers to all models rendered in the scene.
    typedef std::list<BaseModel*> ModelList;

    Application(GLFWwindow* pWin);
    ~Application();
    void start();
    void update(float dtime);
    void draw();
    void end();

    /// Template utility to clamp a value between a minimum and maximum.
    template <typename T>
    T clamp(const T& value, const T& minVal, const T& maxVal) {
        if (value < minVal) return minVal;
        if (value > maxVal) return maxVal;
        return value;
    }



protected:
    // --- Main Data ---
    Camera Cam;                 
    GLFWwindow* pWindow = nullptr; 
    ModelList Models;              
    Terrain* pTerrain = nullptr;  
    LavaModel* pLava = nullptr;
    BallController* pBallController = nullptr; 

    ///Structure representing a checkpoint in the scene.
    struct Checkpoint {
        Vector     position;
        bool       activated; 
        BaseModel* model;
    };
    std::vector<Checkpoint> checkpoints;  

    Vector respawnPosition = Vector(0, 10, 0);

    // --- Camera Controls ---
    float cameraYaw = 0.0f;
    float targetYaw = 0.0f;
    float rotationSmoothFactor = 5.0f;
    double lastMouseX = 0.0;
    bool firstMouseMove = true;

    // --- Private Helper Methods ---
    void initSkybox();       
    void initTerrain();      
    void initLava();       
    void initBall();       
    void initCheckpoints(); 

    void updateBall(float dtime);
    void updateLava(float dtime);     
    void updateCamera(float dtime);           
    void updateTerrainShaderLighting();
    void updateCheckpoints();
    void handleESCtoExit();

    Vector cameraPos;
};

#endif // APPLICATION_HPP
