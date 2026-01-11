//
//  TriangleBoxModel.cpp
//  CGXcode
//
//  Created by Philipp Lensing on 10.10.16.
//  Copyright © 2016 Philipp Lensing. All rights reserved.
//

#include "TriangleBoxModel.h"
#include <math.h>

TriangleBoxModel::TriangleBoxModel(float Width, float Height, float Depth)
{
    float halfWidth = Width / 2.f;
    float halfHeight = Height / 2.f;
    float halfDepth = Depth / 2.f;


    VB.begin();

    //oben
    VB.addNormal(0, 1, 0);
    VB.addTexcoord0(0, 0);
    VB.addVertex(halfWidth, halfHeight, -halfDepth); // Index 0
    VB.addTexcoord0(0, 1);
    VB.addVertex(halfWidth, halfHeight, halfDepth); // Index 1
    VB.addTexcoord0(1, 0);
    VB.addVertex(-halfWidth, halfHeight, -halfDepth); // Index 2
    VB.addTexcoord0(1, 1);
    VB.addVertex(-halfWidth, halfHeight, halfDepth); // Index 3
    //unten
    VB.addNormal(0, -1, 0);
    VB.addTexcoord0(0, 0);
    VB.addVertex(-halfWidth, -halfHeight, halfDepth); // Index 4
    VB.addTexcoord0(0, 1);
    VB.addVertex(-halfWidth, -halfHeight, -halfDepth); // Index 5
    VB.addTexcoord0(1, 0);
    VB.addVertex(halfWidth, -halfHeight, halfDepth); // Index 6
    VB.addTexcoord0(1, 1);
    VB.addVertex(halfWidth, -halfHeight, -halfDepth); // Index 7
    //vorne
    VB.addNormal(0, 0, 1);
    VB.addTexcoord0(0, 0);
    VB.addVertex(halfWidth, halfHeight, halfDepth); // Index 8
    VB.addTexcoord0(0, 1);
    VB.addVertex(halfWidth, -halfHeight, halfDepth); // Index 9
    VB.addTexcoord0(1, 0);
    VB.addVertex(-halfWidth, halfHeight, halfDepth); // Index 10
    VB.addTexcoord0(1, 1);
    VB.addVertex(-halfWidth, -halfHeight, halfDepth); // Index 11
    //hinten
    VB.addNormal(0, 0, -1);
    VB.addTexcoord0(0, 0);
    VB.addVertex(halfWidth, halfHeight, -halfDepth); // Index 12
    VB.addTexcoord0(0, 1);
    VB.addVertex(halfWidth, -halfHeight, -halfDepth); // Index 13
    VB.addTexcoord0(1, 0);
    VB.addVertex(-halfWidth, halfHeight, -halfDepth); // Index 14
    VB.addTexcoord0(1, 1);
    VB.addVertex(-halfWidth, -halfHeight, -halfDepth); // Index 15
    //links
    VB.addNormal(-1, 0, 0);
    VB.addTexcoord0(0, 0);
    VB.addVertex(-halfWidth, halfHeight, halfDepth); // Index 16
    VB.addTexcoord0(0, 1);
    VB.addVertex(-halfWidth, -halfHeight, halfDepth); // Index 17
    VB.addTexcoord0(1, 0);
    VB.addVertex(-halfWidth, halfHeight, -halfDepth); // Index 18
    VB.addTexcoord0(1, 1);
    VB.addVertex(-halfWidth, -halfHeight, -halfDepth); // Index 19
    //rechts
    VB.addNormal(1, 0, 0);
    VB.addTexcoord0(0, 0);
    VB.addVertex(halfWidth, halfHeight, halfDepth); // Index 20
    VB.addTexcoord0(0, 1);
    VB.addVertex(halfWidth, -halfHeight, halfDepth); // Index 21
    VB.addTexcoord0(1, 0);
    VB.addVertex(halfWidth, halfHeight, -halfDepth); // Index 22
    VB.addTexcoord0(1, 1);
    VB.addVertex(halfWidth, -halfHeight, -halfDepth); // Index 23
    VB.end();

    int indices[] = {
            1, 2, 3, 1, 0, 2, // oben
            7, 6, 5, 6, 4, 5, // unten
            9, 10, 11, 9, 8, 10, // vorne
            15, 14, 13, 14, 12, 13, // hinten
            17, 18, 19, 17, 16, 18, // links
            23, 22, 21, 22, 20, 21 // rechts
    };
    IB.begin();
    for (int i = 0; i < 36; ++i)
    {
        IB.addIndex(indices[i]);
    }

    IB.end();
}


void TriangleBoxModel::draw(const BaseCamera& Cam)
{
    BaseModel::draw(Cam);
    VB.activate();
    IB.activate();

    glDrawElements(GL_TRIANGLES, IB.indexCount(), IB.indexFormat(), 0);

    IB.deactivate();
    VB.deactivate();

}
