#ifndef TERRAIN_HPP
#define TERRAIN_HPP

#include <cstdio>
#include "basemodel.h"     
#include "texture.h"      
#include "vertexbuffer.h" 
#include "indexbuffer.h"  
#include <memory>           


class Terrain : public BaseModel {
public:
    Terrain(const char* HeightMap = nullptr, const char* DetailMap1 = nullptr,
        const char* DetailMap2 = nullptr, const char* MixMap = nullptr);


    virtual ~Terrain();

    bool load(const char* HeightMap, const char* DetailMap1, const char* DetailMap2, const char* MixTex);

    Vector normalTri(const Vector& a, const Vector& b, const Vector& c);
    virtual void shader(BaseShader* shader, bool deleteOnDestruction = false);
    virtual BaseShader* shader() const { return BaseModel::shader(); }
    virtual void draw(const BaseCamera& Cam);

    float width() const { return Size.X; }
    float height() const { return Size.Y; }
    float depth() const { return Size.Z; }
    float getHeightAt(float x, float z);

    Vector getNormalAt(float x, float z);
    void width(float v) { Size.X = v; }
    void height(float v) { Size.Y = v; }
    void depth(float v) { Size.Z = v; }
    const Vector& size() const { return Size; }
    void size(const Vector& s) { Size = s; }


protected:
    void applyShaderParameter();

    
    VertexBuffer VB;          
    IndexBuffer IB;           
    Texture DetailTex[2];     
    Texture MixTex;         
    Texture HeightTex;        
    Vector Size;              

    std::unique_ptr<RGBImage> m_pSmoothedHeightMap;
};

#endif /* TERRAIN_HPP */
