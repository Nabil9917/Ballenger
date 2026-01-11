//
//  Model.cpp
//  ogl4
//
//  Created by Philipp Lensing on 21.09.16.
//  Copyright © 2016 Philipp Lensing. All rights reserved.
//

#include "Model.h"
#include "phongshader.h"
#include <list>

Model::Model() : pMeshes(NULL), MeshCount(0), pMaterials(NULL), MaterialCount(0)
{

}
Model::Model(const char* ModelFile, bool FitSize) : pMeshes(NULL), MeshCount(0), pMaterials(NULL), MaterialCount(0)
{
    bool ret = load(ModelFile);
    if (!ret)
        throw std::exception();
}
Model::~Model()
{
    delete[] pMeshes;
    delete[] pMaterials;
    deleteNodes(&RootNode);
}

void Model::deleteNodes(Node* pNode)
{
    if (!pNode)
        return;
    for (unsigned int i = 0; i < pNode->ChildCount; ++i)
        deleteNodes(&(pNode->Children[i]));
    if (pNode->ChildCount > 0)
        delete[] pNode->Children;
    if (pNode->MeshCount > 0)
        delete[] pNode->Meshes;
}

bool Model::load(const char* ModelFile, bool FitSize)
{
    const aiScene* pScene = aiImportFile(ModelFile, aiProcessPreset_TargetRealtime_Fast | aiProcess_TransformUVCoords);

    if (pScene == NULL || pScene->mNumMeshes <= 0)
        return false;

    Filepath = ModelFile;
    Path = Filepath;
    size_t pos = Filepath.rfind('/');
    if (pos == std::string::npos)
        pos = Filepath.rfind('\\');
    if (pos != std::string::npos)
        Path.resize(pos + 1);

    loadMeshes(pScene, FitSize);
    loadMaterials(pScene);
    loadNodes(pScene);

    return true;
}

void Model::loadMeshes(const aiScene* pScene, bool FitSize)
{
 
    if (pScene == NULL || pScene->mNumMeshes <= 0)
        return;

    MeshCount = pScene->mNumMeshes;
    pMeshes = new Mesh[MeshCount];

    this->calcBoundingBox(pScene, BoundingBox);
    float maxDimensionX = fmax(BoundingBox.Max.X, abs(BoundingBox.Min.X));
    float maxDimensionY = fmax(BoundingBox.Max.Y, abs(BoundingBox.Min.Y));
    float maxDimensionZ = fmax(BoundingBox.Max.Z, abs(BoundingBox.Min.Z));
    float maxDimension = fmax(fmax(maxDimensionX, maxDimensionY), maxDimensionZ);

    float scale;
    if (FitSize) {
        scale = (2.5f) / maxDimension;
    }
    else {
        scale = 1;
    }

    for (unsigned int meshIndex = 0; meshIndex < pScene->mNumMeshes; meshIndex++)
    {
        aiMesh* mesh = pScene->mMeshes[meshIndex];
        VertexBuffer& VB = pMeshes[meshIndex].VB;
        IndexBuffer& IB = pMeshes[meshIndex].IB;

        VB.begin();
        for (unsigned int vertexIndex = 0; vertexIndex < mesh->mNumVertices; vertexIndex++)
        {
            aiVector3D aiVector = mesh->mVertices[vertexIndex];
            if (mesh->HasNormals()) VB.addNormal(mesh->mNormals[vertexIndex].x, mesh->mNormals[vertexIndex].y, mesh->mNormals[vertexIndex].z);

            if (mesh->HasTangentsAndBitangents()) {
                VB.addTexcoord1(mesh->mTangents[vertexIndex].x, mesh->mTangents[vertexIndex].y, mesh->mTangents[vertexIndex].z);
                VB.addTexcoord2(mesh->mBitangents[vertexIndex].x, mesh->mBitangents[vertexIndex].y, mesh->mBitangents[vertexIndex].z);
            }
            if (mesh->HasTextureCoords(0)) {
                VB.addTexcoord0(mesh->mTextureCoords[0][vertexIndex].x, -mesh->mTextureCoords[0][vertexIndex].y, mesh->mTextureCoords[0][vertexIndex].z);
            }
            VB.addVertex(Vector(aiVector.x, aiVector.y, aiVector.z) * scale);
        }
        VB.end();

        IB.begin();
        for (unsigned int faceIndex = 0; faceIndex < mesh->mNumFaces; faceIndex++)
        {
            aiFace face = mesh->mFaces[faceIndex];
            for (unsigned int i = 0; i < face.mNumIndices; i++) {
                IB.addIndex(face.mIndices[i]);
            }
        }
        IB.end();

        pMeshes[meshIndex].MaterialIdx = mesh->mMaterialIndex;
    }
}
void Model::loadMaterials(const aiScene* pScene)
{
    MaterialCount = pScene->mNumMaterials;
    pMaterials = new Material[MaterialCount];

    if (pScene->HasMaterials()) {
        for (unsigned int materialID = 0; materialID < pScene->mNumMaterials; ++materialID) {
            aiMaterial* aMat = pScene->mMaterials[materialID];
            pMaterials[materialID] = Material();

            aiColor4D aDiffuse, aSpecular, aAmbient;
            aiGetMaterialColor(aMat, AI_MATKEY_COLOR_DIFFUSE, &aDiffuse);
            aiGetMaterialColor(aMat, AI_MATKEY_COLOR_SPECULAR, &aSpecular);
            aiGetMaterialColor(aMat, AI_MATKEY_COLOR_AMBIENT, &aAmbient);

            pMaterials[materialID].DiffColor = Color(aDiffuse.r, aDiffuse.g, aDiffuse.b);
            pMaterials[materialID].SpecColor = Color(aSpecular.r, aSpecular.g, aSpecular.b);
            pMaterials[materialID].AmbColor = Color(aAmbient.r, aAmbient.g, aAmbient.b);

            aiGetMaterialFloat(aMat, AI_MATKEY_SHININESS, &pMaterials[materialID].SpecExp);

            for (int i = 0; i < aMat->GetTextureCount(aiTextureType_DIFFUSE); ++i) {
                aiString aTextureName;
                aiGetMaterialString(aMat, AI_MATKEY_TEXTURE_DIFFUSE(i), &aTextureName);
                std::string file = Path + "/" + aTextureName.data;
                pMaterials[materialID].DiffTex = Texture::LoadShared(file.data());
            }
        }
    }
}
void Model::calcBoundingBox(const aiScene* pScene, AABB& Box)
{
    aiVector3D* firstVertex = &(pScene->mMeshes[0]->mVertices[0]);
    Vector min(firstVertex->x, firstVertex->y, firstVertex->z);
    Vector max = min;

    for (unsigned int meshNr = 0; meshNr < pScene->mNumMeshes; meshNr++) {
        const aiMesh* mesh = pScene->mMeshes[meshNr];
        aiVector3D* vertices = mesh->mVertices;
        for (unsigned int vertNr = 0; vertNr < mesh->mNumVertices; vertNr++) {
            aiVector3D v = vertices[vertNr];
            min.X = fmin(min.X, v.x);
            min.Y = fmin(min.Y, v.y);
            min.Z = fmin(min.Z, v.z);
            max.X = fmax(max.X, v.x);
            max.Y = fmax(max.Y, v.y);
            max.Z = fmax(max.Z, v.z);
        }
    }
    Box.Min = min;
    Box.Max = max;
}

void Model::loadNodes(const aiScene* pScene)
{
    deleteNodes(&RootNode);
    copyNodesRecursive(pScene->mRootNode, &RootNode);
}

void Model::copyNodesRecursive(const aiNode* paiNode, Node* pNode)
{
    pNode->Name = paiNode->mName.C_Str();
    pNode->Trans = convert(paiNode->mTransformation);

    if (paiNode->mNumMeshes > 0)
    {
        pNode->MeshCount = paiNode->mNumMeshes;
        pNode->Meshes = new int[pNode->MeshCount];
        for (unsigned int i = 0; i < pNode->MeshCount; ++i)
            pNode->Meshes[i] = (int)paiNode->mMeshes[i];
    }

    if (paiNode->mNumChildren <= 0)
        return;

    pNode->ChildCount = paiNode->mNumChildren;
    pNode->Children = new Node[pNode->ChildCount];
    for (unsigned int i = 0; i < paiNode->mNumChildren; ++i)
    {
        copyNodesRecursive(paiNode->mChildren[i], &(pNode->Children[i]));
        pNode->Children[i].Parent = pNode;
    }
}

void Model::applyMaterial(unsigned int index)
{
    if (index >= MaterialCount)
        return;

    PhongShader* pPhong = dynamic_cast<PhongShader*>(shader());
    if (!pPhong) {
        std::cout << "Model::applyMaterial(): WARNING Invalid shader-type. Please apply PhongShader for rendering models.\n";
        return;
    }

    Material* pMat = &pMaterials[index];
    pPhong->ambientColor(pMat->AmbColor);
    pPhong->diffuseColor(pMat->DiffColor);
    pPhong->specularExp(pMat->SpecExp);
    pPhong->specularColor(pMat->SpecColor);
    pPhong->diffuseTexture(pMat->DiffTex);
}

void Model::draw(const BaseCamera& Cam)
{
    if (!pShader) {
        std::cout << "BaseModel::draw() no shader found" << std::endl;
        return;
    }
    pShader->modelTransform(transform());

    std::list<Node*> DrawNodes;
    DrawNodes.push_back(&RootNode);

    while (!DrawNodes.empty())
    {
        Node* pNode = DrawNodes.front();
        Matrix GlobalTransform;

        if (pNode->Parent != NULL)
            pNode->GlobalTrans = pNode->Parent->GlobalTrans * pNode->Trans;
        else
            pNode->GlobalTrans = transform() * pNode->Trans;

        pShader->modelTransform(pNode->GlobalTrans);

        for (unsigned int i = 0; i < pNode->MeshCount; ++i)
        {
            Mesh& mesh = pMeshes[pNode->Meshes[i]];
            mesh.VB.activate();
            mesh.IB.activate();
            applyMaterial(mesh.MaterialIdx);
            pShader->activate(Cam);
            glDrawElements(GL_TRIANGLES, mesh.IB.indexCount(), mesh.IB.indexFormat(), 0);
            mesh.IB.deactivate();
            mesh.VB.deactivate();
        }
        for (unsigned int i = 0; i < pNode->ChildCount; ++i)
            DrawNodes.push_back(&(pNode->Children[i]));

        DrawNodes.pop_front();
    }
}

Matrix Model::convert(const aiMatrix4x4& m)
{
    return Matrix(m.a1, m.a2, m.a3, m.a4,
        m.b1, m.b2, m.b3, m.b4,
        m.c1, m.c2, m.c3, m.c4,
        m.d1, m.d2, m.d3, m.d4);
}



