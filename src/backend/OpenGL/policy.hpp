#ifndef PMGL_POLICY_HPP
#define PMGL_POLICY_HPP

#include <glad/glad.h>
namespace pmgl::OpenGL{
    struct buffer_policy{
        static void create(unsigned int &id){
            glGenBuffers(1, &id);
        }

        static void destroy(unsigned int &id){
           glDeleteBuffers(1, &id); 
        }
    };

    struct vertex_array_policy{
        static void create(unsigned int &id){
            glGenVertexArrays(1, &id);
        }

        static void destroy(unsigned int &id){
           glDeleteVertexArrays(1, &id); 
        }
    };
}

#endif