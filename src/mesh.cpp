#include "PMGL/mesh.hpp"
#include <string>
#include "PMGL/render_command.hpp"
#include <cstddef>
void pmgl::mesh::setupMesh(){
    vbo.upload(std::as_bytes(std::span{vertices}));
    ebo.upload(std::as_bytes(std::span{indices}));

    vao.add_vertex_buffer(vbo, 0, 3, vertex_type::FLOAT, false, sizeof(vertex), (void*)offsetof(vertex, position));
    vao.add_vertex_buffer(vbo, 1, 3, vertex_type::FLOAT, false, sizeof(vertex), (void*)offsetof(vertex, normal));
    vao.add_vertex_buffer(vbo, 2, 2, vertex_type::FLOAT, false, sizeof(vertex), (void*)offsetof(vertex, texCoord));
    vao.set_indices_buffer(ebo);
}


pmgl::mesh::mesh(const std::vector<vertex>& vert, const std::vector<unsigned int>& ind, const std::vector<texture>& text) 
                : vertices(vert), indices(ind) , textures(text), vbo(buffer::type::vertex), ebo(buffer::type::index){
    setupMesh();
}

pmgl::mesh::~mesh() = default;
pmgl::mesh::mesh(mesh &&) = default;
pmgl::mesh &pmgl::mesh::operator=(mesh &&) = default;

void pmgl::mesh::draw(const shader &shad) const{
    vao.bind();
    pmgl::draw(vao, static_cast<unsigned int>(vertices.size()), primitive::triangles);
}

