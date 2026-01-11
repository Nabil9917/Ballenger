#ifndef LavaModel_hpp
#define LavaModel_hpp

#include <cstdio>
#include "basemodel.h"    
#include "vertexbuffer.h" 
#include "indexbuffer.h"  
#include "texture.h"      
#include "Vector.h"      

//
// LavaModel Class
//
// This class represents an animated lava surface. It is derived from BaseModel
// and encapsulates the geometry (a simple quad), a lava texture, and a timer
// used for animating the lava. The vertical position oscillates in a sinusoidal
// manner to simulate a flowing lava effect. Additionally, the model updates its
// shader (a LavaShader) with the current time to animate the texture if needed.
//
class LavaModel : public BaseModel {
public:
    LavaModel(float Width, float Depth);
    virtual ~LavaModel() {}
    virtual void draw(const BaseCamera& Cam) override;

    void update(float deltaTime);
    void setPosition(const Vector& pos);
    Vector getPosition() const;

protected:
    VertexBuffer VB;   
    IndexBuffer IB;    
    Texture LavaTexture; 
    Vector Position;      
    float elapsedTime;
};

#endif /* LavaModel_hpp */
