#include "PMGL/buffer.h"
#include "backend/OpenGL/policy.hpp"
#include "backend/OpenGL/GLObject.hpp"
#include <glad/glad.h>


namespace{
    GLenum to_gl(pmgl::buffer::type t){
        return t == pmgl::buffer::type::vertex ? GL_ARRAY_BUFFER : GL_ELEMENT_ARRAY_BUFFER;
    }
}


using buffer_policy = pmgl::OpenGL::buffer_policy;
class pmgl::buffer::buffer_impl{
    public:
        pmgl::OpenGL::GLObject<buffer_policy> handle;
        GLenum target;
        size_t size;
};

pmgl::buffer::buffer(type t) : implementation(std::make_unique<buffer_impl>()) {
    implementation->target = to_gl(t);
}

pmgl::buffer::~buffer() = default;
pmgl::buffer::buffer(buffer &&) = default;
pmgl::buffer &pmgl::buffer::operator=(buffer &&) = default;



void pmgl::buffer::bind() const
{
    glBindBuffer(implementation->target, implementation->handle.id());
}

void pmgl::buffer::upload(std::span<const std::byte> data){
    bind();
    glBufferData(implementation->target, static_cast<GLsizeiptr>(data.size()), data.data(), GL_STATIC_DRAW);
    implementation->size = data.size();
}

size_t pmgl::buffer::get_size() const{
    return implementation->size;
}

unsigned int pmgl::buffer::native_handle() const{
    return implementation->handle.id();
}
