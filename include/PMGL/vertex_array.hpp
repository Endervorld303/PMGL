#ifndef PMGL_VERTEX_ARRAY_H
#define PMGL_VERTEX_ARRAY_H

#include <memory>
#include "PMGL/buffer.h"
#include "PMGL/base.hpp"

namespace pmgl{
    enum class vertex_type{
        FLOAT,
        INT,
        UBYTE
    };


    class vertex_array{
        private:
            class vertex_array_impl;
            std::unique_ptr<vertex_array_impl> impl;
        
        public:
            vertex_array();
            ~vertex_array();
        
            vertex_array(const vertex_array&) = delete;
            vertex_array& operator=(const vertex_array&) = delete;
        
            vertex_array(vertex_array&&) noexcept;
            vertex_array& operator=( vertex_array&&) noexcept;
        
            void bind() const;
            void unbind() const;
            void add_vertex_buffer(const buffer&, unsigned int position, unsigned int elements, vertex_type, bool normalized , size_t, const void* offset);
            void set_indices_buffer(const buffer&);

            bool has_indices() const;
            unsigned int get_index_count() const;
    };

}


#endif