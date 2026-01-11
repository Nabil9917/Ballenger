#include "LavaModel.h"
#include "phongshader.h"  
#include "LavaShader.h"   

#ifdef WIN32
#define ASSET_DIRECTORY "../../assets/"
#else
#define ASSET_DIRECTORY "../assets/"
#endif

// -----------------------------------------------------------------------------
// Constructor: Initializes the lava model geometry, loads the texture, sets up
// the index and vertex buffers, and applies the LavaShader.
// -----------------------------------------------------------------------------
LavaModel::LavaModel(float Width, float Depth)
    : elapsedTime(0.0f), Position(0, 1.0f, 0)  // Start with a base height of 1.0
{
    LavaTexture.load(ASSET_DIRECTORY "lava.png");


    VB.begin();

    // Vertex 1: Bottom-Left
    VB.addNormal(Vector(0, 1, 0));    // Normal pointing upward.
    VB.addTexcoord0(0, 0);            // Texture coordinate (0,0).
    VB.addVertex(Vector(-Width / 2, 0, -Depth / 2));

    // Vertex 2: Bottom-Right
    VB.addNormal(Vector(0, 1, 0));
    VB.addTexcoord0(1, 0);
    VB.addVertex(Vector(Width / 2, 0, -Depth / 2));

    // Vertex 3: Top-Right
    VB.addNormal(Vector(0, 1, 0));
    VB.addTexcoord0(1, 1);
    VB.addVertex(Vector(Width / 2, 0, Depth / 2));

    // Vertex 4: Top-Left
    VB.addNormal(Vector(0, 1, 0));
    VB.addTexcoord0(0, 1);
    VB.addVertex(Vector(-Width / 2, 0, Depth / 2));
    VB.end();

   
    IB.begin();
    // First triangle: vertices 0, 1, 2.
    IB.addIndex(0);
    IB.addIndex(1);
    IB.addIndex(2);
    // Second triangle: vertices 2, 3, 0.
    IB.addIndex(2);
    IB.addIndex(3);
    IB.addIndex(0);
    IB.end();

    // -------------------------------------------------------------------------
    // Create and Apply the Lava Shader
    // -------------------------------------------------------------------------
    LavaShader* shader = new LavaShader(ASSET_DIRECTORY);
    // Set the diffuse texture for the shader.
    shader->diffuseTexture(&LavaTexture);
    this->shader(shader, true);

    // Set the initial position of the lava model.
    setPosition(Position);
}


void LavaModel::setPosition(const Vector& pos) {
    Position = pos;
    Matrix transform;
    transform.translation(Position);
    this->transform(transform);
}

Vector LavaModel::getPosition() const {
    return Position;
}


void LavaModel::update(float deltaTime) {
    // Accumulate elapsed time.
    elapsedTime += deltaTime;

    // Compute vertical oscillation using a sine function.
    float amplitude = 0.8f;  
    float speed = 0.8f;      
    float baseHeight = 1.0f; 
    float lavaHeight = sin(elapsedTime * speed) * amplitude + baseHeight;

    // Update the lava's position (only the Y coordinate changes).
    setPosition(Vector(Position.X, lavaHeight, Position.Z));

    // Update the shader's time uniform so that the lava texture can be animated.
    LavaShader* lavaShader = dynamic_cast<LavaShader*>(this->pShader);
    if (lavaShader) {
        lavaShader->setTime(elapsedTime);
    }
}


void LavaModel::draw(const BaseCamera& Cam) {
    // Disable backface culling so that both sides of the lava quad are rendered.
    glDisable(GL_CULL_FACE);

    VB.activate();
    IB.activate();

    BaseModel::draw(Cam);

    glDrawElements(GL_TRIANGLES, IB.indexCount(), IB.indexFormat(), 0);

    IB.deactivate();
    VB.deactivate();

    glEnable(GL_CULL_FACE);
}
