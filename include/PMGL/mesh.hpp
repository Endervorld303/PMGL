#ifndef MESH_H
#define MESH_H

#include <glm/glm.hpp>
#include <string>
#include <vector>

#include "PMGL/shader.hpp"
#include "PMGL/buffer.h"
#include "PMGL/base.hpp"
#include "PMGL/vertex_array.hpp"

namespace pmgl{
    class mesh{
        private:
            std::vector<vertex> vertices;
            std::vector<unsigned int> indices;
            std::vector<texture> textures;
            
            buffer vbo;
            buffer ebo;
            vertex_array vao;
            void setupMesh();

        public:
            mesh(const std::vector<vertex> &vert, const std::vector<unsigned int> &ind, const std::vector<texture> &text);
            ~mesh();
            mesh(const mesh&) = delete;
            mesh& operator=(const mesh&) = delete;
            mesh(mesh&&);
            mesh& operator=(mesh&&);

            void draw(const shader& shad) const;
        };
        

}

#endif