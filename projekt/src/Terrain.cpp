//
//  Terrain.cpp
//  ogl4
//
//  Created by Philipp Lensing on 16.09.16.
//  Copyright © 2016 Philipp Lensing. All rights reserved.
//

#include "Terrain.h"
#include "rgbimage.h"
#include "Terrainshader.h"
#include <algorithm>
#include <cmath>
#include <memory>
#include <vector>


Terrain::Terrain(const char* HeightMap, const char* DetailMap1, const char* DetailMap2, const char* MixMap)
    : Size(10, 1, 10) // Default terrain size: width=10, height=1, depth=10.
{
    if (HeightMap && DetailMap1 && DetailMap2)
    {
        bool loaded = load(HeightMap, DetailMap1, DetailMap2, MixMap);
        if (!loaded)
            throw std::exception();
    }
}


Terrain::~Terrain()
{
    
}

bool Terrain::load(const char* HeightMap, const char* DetailMap1, const char* DetailMap2, const char* MixTex)
{
    if (!HeightTex.load(HeightMap))
        return false;
    if (!DetailTex[0].load(DetailMap1))
        return false;
    if (!DetailTex[1].load(DetailMap2))
        return false;
    if (!this->MixTex.load(MixTex))
        return false;

    const RGBImage* pOriginalHeightMap = HeightTex.getRGBImage();
    if (!pOriginalHeightMap)
    {
        std::cerr << "Failed to retrieve original height map." << std::endl;
        return false;
    }

    
    m_pSmoothedHeightMap.reset(new RGBImage(pOriginalHeightMap->width(), pOriginalHeightMap->height()));

    RGBImage::GaussFilter(*m_pSmoothedHeightMap, *pOriginalHeightMap, 1.0f);

    // Optionally
    // m_pSmoothedHeightMap->saveToDisk("smoothed_height.bmp");

    const RGBImage* pHeightImg = m_pSmoothedHeightMap.get();
    unsigned int imgWidth = HeightTex.getRGBImage()->width();
    unsigned int imgHeight = HeightTex.getRGBImage()->height();

   
    std::vector<Vector> vertices(imgWidth * imgHeight);
    std::vector<Vector> normals(imgWidth * imgHeight, Vector(0, 0, 0));

    float offsetX = -0.5f;
    float offsetZ = -0.5f;

    for (unsigned int i = 0; i < imgHeight; ++i)
    {
        for (unsigned int j = 0; j < imgWidth; ++j)
        {
            float normali = static_cast<float>(i) / (imgHeight - 1);
            float normalj = static_cast<float>(j) / (imgWidth - 1);
            float avgHeight = (pHeightImg->getPixelColor(j, i).R +
                pHeightImg->getPixelColor(j, i).G +
                pHeightImg->getPixelColor(j, i).B) / 3.0f;
            vertices[i * imgWidth + j] = Vector(offsetX + normalj, avgHeight, offsetZ + normali);
        }
    }


    IB.begin();
    for (unsigned int i = 0; i < imgHeight - 1; i++) {
        for (unsigned int j = 0; j < imgWidth - 1; j++) {
            unsigned int pos = i * imgWidth + j;
            // Triangle 1
            IB.addIndex(pos + imgWidth);
            IB.addIndex(pos + 1);
            IB.addIndex(pos);
            // Triangle 2
            IB.addIndex((pos + 1) + imgWidth);
            IB.addIndex(pos + 1);
            IB.addIndex(pos + imgWidth);
        }
    }
    IB.end();

    for (unsigned int i = 0; i < IB.indexCount(); i += 3) {
        unsigned int a = IB.indices()[i];
        unsigned int b = IB.indices()[i + 1];
        unsigned int c = IB.indices()[i + 2];
        Vector n = normalTri(vertices[a], vertices[b], vertices[c]);
        normals[a] = normals[a] + n;
        normals[b] = normals[b] + n;
        normals[c] = normals[c] + n;
    }

 
    VB.begin();
    for (unsigned int i = 0; i < imgHeight; ++i) {
        for (unsigned int j = 0; j < imgWidth; ++j) {
            float normali = static_cast<float>(i) / (imgHeight - 1);
            float normalj = static_cast<float>(j) / (imgWidth - 1);
            VB.addTexcoord0(normalj, normali, 0);
            VB.addNormal(normals[i * imgWidth + j].normalize());
            VB.addVertex(vertices[i * imgWidth + j]);
        }
    }
    VB.end();
    return true;
}

void Terrain::shader(BaseShader* shader, bool deleteOnDestruction)
{
    BaseModel::shader(shader, deleteOnDestruction);
}


void Terrain::draw(const BaseCamera& Cam)
{
    applyShaderParameter();
    BaseModel::draw(Cam);

    VB.activate();
    IB.activate();

    glDrawElements(GL_TRIANGLES, IB.indexCount(), IB.indexFormat(), 0);

    IB.deactivate();
    VB.deactivate();
}


void Terrain::applyShaderParameter()
{
    TerrainShader* Shader = dynamic_cast<TerrainShader*>(BaseModel::shader());
    if (!Shader)
        return;

    Shader->mixTex(&MixTex);
    for (int i = 0; i < 2; i++)
        Shader->detailTex(i, &DetailTex[i]);

    Shader->scaling(Size);

}

//------------------------------------------------------------------------------
// Compute the Normal for a Triangle
//------------------------------------------------------------------------------
Vector Terrain::normalTri(const Vector& a, const Vector& b, const Vector& c) {
    Vector triangleNormal = (b - a).cross(c - a);
    return triangleNormal.normalize();
}

float Terrain::getHeightAt(float x, float z)
{
    const RGBImage* heightImage = m_pSmoothedHeightMap ? m_pSmoothedHeightMap.get() : HeightTex.getRGBImage();
    if (!heightImage)
        return 0.0f;

    unsigned int imgWidth = heightImage->width();
    unsigned int imgHeight = heightImage->height();

    float terrainWidth = Size.X;
    float terrainDepth = Size.Z;

    float pixelX = (x + terrainWidth * 0.5f) / terrainWidth * imgWidth;
    float pixelZ = (z + terrainDepth * 0.5f) / terrainDepth * imgHeight;

    int x0 = static_cast<int>(pixelX);
    int z0 = static_cast<int>(pixelZ);
    int x1 = std::min(x0 + 1, static_cast<int>(imgWidth - 1));
    int z1 = std::min(z0 + 1, static_cast<int>(imgHeight - 1));

    // Compute fractional parts for bilinear interpolation
    float sx = pixelX - x0;
    float sz = pixelZ - z0;

    // Get intensity values (average of R, G, B) from the four neighboring pixels
    float h00 = (heightImage->getPixelColor(x0, z0).R +
        heightImage->getPixelColor(x0, z0).G +
        heightImage->getPixelColor(x0, z0).B) / 3.0f;
    float h10 = (heightImage->getPixelColor(x1, z0).R +
        heightImage->getPixelColor(x1, z0).G +
        heightImage->getPixelColor(x1, z0).B) / 3.0f;
    float h01 = (heightImage->getPixelColor(x0, z1).R +
        heightImage->getPixelColor(x0, z1).G +
        heightImage->getPixelColor(x0, z1).B) / 3.0f;
    float h11 = (heightImage->getPixelColor(x1, z1).R +
        heightImage->getPixelColor(x1, z1).G +
        heightImage->getPixelColor(x1, z1).B) / 3.0f;

    // Bilinearly interpolate between the four values.
    float h0 = (1 - sx) * h00 + sx * h10;
    float h1 = (1 - sx) * h01 + sx * h11;
    float interpolatedHeight = (1 - sz) * h0 + sz * h1;

    // Scale the height by the vertical dimension (Size.Y) of the terrain.
    return interpolatedHeight * Size.Y;
}

//------------------------------------------------------------------------------
// Get Approximate Terrain Normal at (x, z)
//------------------------------------------------------------------------------
Vector Terrain::getNormalAt(float x, float z) {
    // Sample heights slightly offset from the query point to approximate gradients.
    float hL = getHeightAt(x - 0.1f, z);
    float hR = getHeightAt(x + 0.1f, z);
    float hD = getHeightAt(x, z - 0.1f);
    float hU = getHeightAt(x, z + 0.1f);

    Vector normal = Vector(hL - hR, 0.2f, hD - hU);
    return normal.normalize();
}
