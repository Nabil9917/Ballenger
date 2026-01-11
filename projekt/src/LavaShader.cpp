#include "LavaShader.h" 

#ifdef WIN32
#define ASSET_DIRECTORY "../../assets/"
#else
#define ASSET_DIRECTORY "../assets/"
#endif

// -----------------------------------------------------------------------------
// Constructor: LavaShader
//
// This constructor initializes a LavaShader object by constructing the base 
// PhongShader (with a parameter indicating that the shader is not to be deleted 
// automatically by the base class), and sets currentTime to zero.
//
// -----------------------------------------------------------------------------
LavaShader::LavaShader(const std::string& AssetDirectory)
    : PhongShader(false), 
    currentTime(0.0f)    
{
    std::string VSFile = AssetDirectory + "vslava.glsl";
    std::string FSFile = AssetDirectory + "fslava.glsl";

    if (!load(VSFile.c_str(), FSFile.c_str())) {
        throw std::runtime_error("Failed to load Lava Shader.");
    }

    PhongShader::assignLocations();
    TimeLoc = getParameterID("time");
}

void LavaShader::activate(const BaseCamera& Cam) const {
    PhongShader::activate(Cam);

    setParameter(getParameterID("modelMatrix"), this->modelTransform());
    setParameter(getParameterID("viewMatrix"), Cam.getViewMatrix());
    setParameter(getParameterID("projectionMatrix"), Cam.getProjectionMatrix());
    setParameter(TimeLoc, currentTime);
}

// -----------------------------------------------------------------------------
// setTime()
// 
// A simple setter method that updates the internal currentTime value. This value 
// is later passed to the shader (in activate()) to drive time-based animation effects.
// -----------------------------------------------------------------------------
void LavaShader::setTime(float time) {
    currentTime = time;
}
