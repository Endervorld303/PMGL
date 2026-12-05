#ifndef RENDER_COMMAND_H
#define RENDER_COMMAND_H
#include "PMGL/vertex_array.hpp"
#include "PMGL/shader.hpp"
#include "PMGL/window.hpp"

namespace pmgl{
    enum class primitive{
        triangles,
        lines,
        point
    };

    bool load_backend(window&);
    void draw(const vertex_array& vao, unsigned int vertex_count, primitive, unsigned int start = 0);
    void clear(float red, float green, float blue, float alpha);
    void set_viewport(int x, int y, int w, int h);
}
#endif