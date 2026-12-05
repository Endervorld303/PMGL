#include "PMGL/render_command.hpp"
#include <GLAD/glad.h>
#include <glfw/glfw3.h>

namespace{
    GLenum to_gl(pmgl::primitive p){
        switch(p){
            case pmgl::primitive::triangles: return GL_TRIANGLES;
            case pmgl::primitive::lines: return GL_LINES;
            case pmgl::primitive::point: return GL_POINTS;
            
            default:
            return GL_TRIANGLES;
        }
    }
}

bool pmgl::load_backend(pmgl::window& w){
    w.active();
    return gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);
}

void pmgl::draw(const vertex_array &vao, unsigned int vertex_count, primitive p, unsigned int start){
    if(vao.has_indices()){
        glDrawElements(to_gl(p), vao.get_index_count(), GL_UNSIGNED_INT, reinterpret_cast<const void*>(start * sizeof(unsigned int)));
    }else{
        glDrawArrays(to_gl(p), start, vertex_count);
    }
}

void pmgl::clear(float red, float green, float blue, float alpha){
    glClearColor(red, green, blue, alpha);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void pmgl::set_viewport(int x, int y, int w, int h){
    glViewport(x, y, w, h);
}
