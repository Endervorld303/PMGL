#include "PMGL/vertex_array.hpp"
#include "glad/glad.h"
#include  "backend/OpenGL/GLObject.hpp"
#include  "backend/OpenGL/policy.hpp"

namespace{
    GLenum to_gl(pmgl::vertex_type t){
        switch(t){
            case pmgl::vertex_type::FLOAT:
            return GL_FLOAT;
            case pmgl::vertex_type::INT:
            return GL_INT;
            case pmgl::vertex_type::UBYTE:
            return GL_UNSIGNED_BYTE;
            default:
            return GL_FLOAT;
        }
    }
}



class pmgl::vertex_array::vertex_array_impl{
    public:
        pmgl::OpenGL::GLObject<pmgl::OpenGL::vertex_array_policy> handle;
        bool has_index = false;
        unsigned int index = 0;
};

pmgl::vertex_array::vertex_array() : impl(std::make_unique<vertex_array_impl>()){}
pmgl::vertex_array::~vertex_array() = default;
pmgl::vertex_array::vertex_array(vertex_array &&) noexcept = default;
pmgl::vertex_array &pmgl::vertex_array::operator=(vertex_array &&) noexcept = default;

void pmgl::vertex_array::bind() const
{
    glBindVertexArray(impl->handle.id());
}

void pmgl::vertex_array::unbind() const{
    glBindVertexArray(0);
}

void pmgl::vertex_array::add_vertex_buffer(const buffer& vbo, unsigned int location, unsigned int n_elements, vertex_type t, bool _normal ,size_t stride , const void* offset){
    bind();
    vbo.bind();
    glEnableVertexAttribArray(location);

    if(t == vertex_type::INT){
        glVertexAttribIPointer(location, static_cast<GLuint>(n_elements), to_gl(t), static_cast<GLsizei>(stride), offset);
    }else{
        glVertexAttribPointer(location, static_cast<GLuint>(n_elements), to_gl(t), _normal ? GL_TRUE : GL_FALSE, static_cast<GLsizei>(stride), offset);
    }
    unbind();
}

void pmgl::vertex_array::set_indices_buffer(const buffer &ebo){
    bind();
    ebo.bind();
    impl->has_index = true;
    impl->index = static_cast<unsigned int>(ebo.get_size()/sizeof(unsigned int));
    unbind();
}

bool pmgl::vertex_array::has_indices() const{
    return impl->has_index;
}

unsigned int pmgl::vertex_array::get_index_count() const{
    return impl->index;
}
