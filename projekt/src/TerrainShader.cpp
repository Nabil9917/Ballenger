#include "TerrainShader.h"
#include <string>


TerrainShader::TerrainShader(const std::string& AssetDirectory)
    : PhongShader(false),          
    Scaling(1, 1, 1),             
    MixTex(NULL),                 
    LavaLightPos(0, 0, 0),         
    LavaLightColor(1, 0.6, 0.3),   
    LavaIntensity(2.0f),        
    LavaHeight(0.0f)           
{
    std::string VSFile = AssetDirectory + "vsterrain.glsl";
    std::string FSFile = AssetDirectory + "fsterrain.glsl";

    if (!load(VSFile.c_str(), FSFile.c_str()))
        throw std::exception();

    PhongShader::assignLocations();
    specularColor(Color(0, 0, 0));

    MixTexLoc = getParameterID("MixTex");
    ScalingLoc = getParameterID("Scaling");
    GrenzeLoc = getParameterID("grenze");

    for (int i = 0; i < DETAILTEX_COUNT; i++) {
        DetailTex[i] = NULL;
        std::string s = "DetailTex[" + std::to_string(i) + "]";
        DetailTexLoc[i] = getParameterID(s.c_str());
    }

    // --- Retrieve Uniform Locations for Lava-Glow Parameters ---
    LavaLightPosLoc = getParameterID("LavaLightPos");
    LavaLightColorLoc = getParameterID("LavaLightColor");
    LavaIntensityLoc = getParameterID("LavaIntensity");
    LavaHeightLoc = getParameterID("LavaHeight");
}


void TerrainShader::activate(const BaseCamera& Cam) const {
    PhongShader::activate(Cam);

    int slot = 0;
    activateTex(MixTex, MixTexLoc, slot++);

    for (int i = 0; i < DETAILTEX_COUNT; i++)
        activateTex(DetailTex[i], DetailTexLoc[i], slot++);

    setParameter(ScalingLoc, Scaling);
    setParameter(GrenzeLoc, grenze);

    // Set the lava-glow uniforms.
    setParameter(LavaLightPosLoc, LavaLightPos);
    setParameter(LavaLightColorLoc, LavaLightColor);
    setParameter(LavaIntensityLoc, LavaIntensity);
    setParameter(LavaHeightLoc, LavaHeight);
}


void TerrainShader::deactivate() const {
    PhongShader::deactivate();
    for (int i = DETAILTEX_COUNT - 1; i >= 0; i--)
        if (DetailTex[i] && DetailTexLoc[i] >= 0)
            DetailTex[i]->deactivate();
    if (MixTex)
        MixTex->deactivate();
}


void TerrainShader::activateTex(const Texture* pTex, GLint Loc, int slot) const {
    if (pTex && Loc >= 0) {
        pTex->activate(slot);
        setParameter(Loc, slot);
    }
}


void TerrainShader::setLavaHeight(float height) {
    LavaHeight = height;
    LavaIntensity = std::max(LavaIntensity, 1.5f);
}
