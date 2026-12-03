#include "PMGL/model.hpp"
#include "PMGL/mesh.hpp"
#include "PMGL/base.hpp"
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>


namespace{
    void processVertex(const aiMesh *meshe, std::vector<pmgl::vertex> &vertices);
    void processIndices(const aiMesh *meshe, std::vector<unsigned int> &indices);
    void processTextures(const aiMesh *meshe, const aiScene *scene, std::vector<pmgl::texture> &textures, std::vector<pmgl::texture>&, std::string_view);
    void processNode(aiNode *node, const aiScene *scene, std::vector<pmgl::mesh>& meshes, std::vector<pmgl::texture> &loaded_texture, std::string_view directory);
    pmgl::mesh processMesh(aiMesh *meshe, const aiScene *scene, std::vector<pmgl::texture> &loaded_textures, std::string_view& directory);
    std::vector<pmgl::texture> loadMaterialTextures(aiMaterial *mat, aiTextureType type, std::string type_name, std::vector<pmgl::texture> &loaded_textures, std::string_view directory); 
    
    void processVertex(const aiMesh *meshe, std::vector<pmgl::vertex> &vertices){
        for(unsigned int i = 0; i < meshe->mNumVertices; i++){
            pmgl::vertex ver;
            glm::vec3 temp_vec;

            //Vertices
            temp_vec.x = meshe->mVertices[i].x;
            temp_vec.y = meshe->mVertices[i].y;
            temp_vec.z = meshe->mVertices[i].z;
            ver.position = temp_vec;

            //Normals
            temp_vec.x = meshe->mNormals[i].x;
            temp_vec.y = meshe->mNormals[i].y;
            temp_vec.z = meshe->mNormals[i].z;
            ver.normal = temp_vec;

            //Texture Coordinates
            if(meshe->mTextureCoords[0]){
                glm::vec2 temp_vec;
                temp_vec.x = meshe->mTextureCoords[0][i].x;
                temp_vec.y = meshe->mTextureCoords[0][i].y;
                ver.texCoord = temp_vec;
            }else{
                ver.texCoord = glm::vec2(0.0f, 0.0f);
            }
            vertices.push_back(ver);
        }
    }

    void processIndices(const aiMesh *meshe, std::vector<unsigned int> &indices){
        for(size_t i = 0; i < meshe->mNumFaces; i++){
            aiFace face = meshe->mFaces[i];
            for(size_t j = 0; j < face.mNumIndices; j++){
                indices.push_back(face.mIndices[j]);
            }
        }
    }

    void processTextures(const aiMesh *meshe, const aiScene *scene, std::vector<pmgl::texture> &textures, std::vector<pmgl::texture> &loaded_textures, std::string_view directory){
        if(meshe->mMaterialIndex < scene->mNumMaterials){
            aiMaterial *material = scene->mMaterials[meshe->mMaterialIndex];
            std::vector<pmgl::texture> diffuseMaps = loadMaterialTextures(material, aiTextureType_DIFFUSE, "texture_diffuse", loaded_textures, directory);
            textures.insert(textures.end(), diffuseMaps.begin(), diffuseMaps.end());
            std::vector<pmgl::texture> specularMaps = loadMaterialTextures(material, aiTextureType_SPECULAR, "texture_specular", loaded_textures, directory);
            textures.insert(textures.end(), specularMaps.begin(), specularMaps.end());
        }
    }

    void processNode(aiNode *node, const aiScene *scene, std::vector<pmgl::mesh>& meshes, std::vector<pmgl::texture> &loaded_texture, std::string_view directory){
        for(unsigned int i = 0; i < node->mNumMeshes; i++){
            aiMesh *mesh = scene->mMeshes[node->mMeshes[i]];
            meshes.push_back(processMesh(mesh, scene, loaded_texture, directory));
        }
        for(unsigned int i = 0; i < node->mNumChildren; i++){
            processNode(node->mChildren[i], scene, meshes, loaded_texture, directory);
        }
    }

    pmgl::mesh processMesh(aiMesh *meshe, const aiScene *scene, std::vector<pmgl::texture> &loaded_textures, std::string_view& directory){
        std::vector<pmgl::vertex> vertices;
        std::vector<unsigned int> indices;
        std::vector<pmgl::texture> textures;

        processVertex(meshe, vertices);
        processIndices(meshe, indices);
        processTextures(meshe, scene, textures, loaded_textures, directory);
        return pmgl::mesh(vertices, indices, textures);
    }

    std::vector<pmgl::texture> loadMaterialTextures(aiMaterial * mat, aiTextureType type, std::string type_name, std::vector<pmgl::texture> &loaded_textures, std::string_view directory){
        std::vector<pmgl::texture> texs;
        for(size_t i = 0; i < mat->GetTextureCount(type); i++){
            aiString str;
            mat->GetTexture(type, i, &str);
            bool skip = false;
            for(size_t j = 0; j < loaded_textures.size(); j++){
                if(std::strcmp(loaded_textures[j].path.data(), str.C_Str()) == 0){
                    texs.push_back(loaded_textures[j]);
                    skip = true;
                    break;
                }
            }
            if(!skip){
                pmgl::texture tex;
                tex.id = pmgl::load_texture(std::string(str.C_Str()), directory);
                tex.type = type_name;
                tex.path = str.C_Str();
                texs.push_back(tex);
                loaded_textures.push_back(tex);
            }
        }
        return texs;
    }
}


void pmgl::model::loadModel(std::string path){
    Assimp::Importer import;
    const aiScene *scene = import.ReadFile(path, aiProcess_Triangulate | aiProcess_FlipUVs);

    if(!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode){
        std::cout << "ERROR::ASSIMP::" << import.GetErrorString() << std::endl;
        return;
    }
    directory = path.substr(0, path.find_last_of("/\\"));

    processNode(scene->mRootNode, scene, meshes, loaded_textures, directory);
}


pmgl::model::model(const std::string &path){
    loadModel(path);
}

void pmgl::model::draw(const shader &shad) const{
   for(auto& s_mesh : meshes){
        s_mesh.draw(shad);
    }
}
