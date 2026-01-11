#ifndef LavaShader_hpp
#define LavaShader_hpp

#include "phongshader.h"
#include <string>

class LavaShader : public PhongShader {
public:
    LavaShader(const std::string& AssetDirectory);
    virtual void activate(const BaseCamera& Cam) const override;
    void setTime(float time);

protected:
    GLint TimeLoc;
    float currentTime;
};

#endif /* LavaShader_hpp */
