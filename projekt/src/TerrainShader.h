#ifndef TERRAINSHADER_HPP
#define TERRAINSHADER_HPP

#include <cstdio>
#include <cassert>
#include "PhongShader.h"


class TerrainShader : public PhongShader {
public:
    // Enumeration for detail textures
    enum {
        DETAILTEX0 = 0,
        DETAILTEX1,
        DETAILTEX_COUNT
    };

    TerrainShader(const std::string& AssetDirectory);

    virtual ~TerrainShader() {}

    virtual void activate(const BaseCamera& Cam) const;
    virtual void deactivate() const;

    // Accessors for detail and mix textures.
    const Texture* detailTex(unsigned int idx) const {
        assert(idx < DETAILTEX_COUNT);
        return DetailTex[idx];
    }
    const Texture* mixTex() const { return MixTex; }

    // Mutators to assign detail and mix textures.
    void detailTex(unsigned int idx, const Texture* pTex) {
        assert(idx < DETAILTEX_COUNT);
        DetailTex[idx] = pTex;
    }
    void mixTex(const Texture* pTex) { MixTex = pTex; }

    // Set and get the scaling vector for terrain.
    void scaling(const Vector& s) { Scaling = s; }
    const Vector& scaling() const { return Scaling; }

    // --- Lava-Glow Uniform Setters ---
    void setLavaLightPos(const Vector& pos) { LavaLightPos = pos; }
    void setLavaLightColor(const Vector& color) { LavaLightColor = color; }
    void setLavaIntensity(float intensity) { LavaIntensity = intensity; }
    void setLavaHeight(float height);

private:
    void activateTex(const Texture* pTex, GLint Loc, int slot) const;

    const Texture* MixTex;
    const Texture* DetailTex[DETAILTEX_COUNT];

    Vector Scaling;
    float grenze;

    GLint MixTexLoc;
    GLint DetailTexLoc[DETAILTEX_COUNT];
    GLint ScalingLoc;
    GLint GrenzeLoc;

    // --- Lava-Glow Uniforms ---
    Vector LavaLightPos;     
    Vector LavaLightColor;    
    float LavaIntensity;    
    float LavaHeight;         

    // Cached uniform locations for the lava-glow parameters.
    GLint LavaLightPosLoc;
    GLint LavaLightColorLoc;
    GLint LavaIntensityLoc;
    GLint LavaHeightLoc;
};

#endif /* TERRAINSHADER_HPP */
