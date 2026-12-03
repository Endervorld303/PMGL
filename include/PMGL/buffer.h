#ifndef PMGL_BUFFER_H
#define PMGL_BUFFER_H
#include <cstddef>
#include <memory>

namespace pmgl{
    class buffer{
        private:
        class buffer_impl;
        std::unique_ptr<buffer_impl> implementation;

        public:
        enum class type{
            vertex,
            index,
        };

        explicit buffer(type);
        ~buffer();

        buffer(const buffer &) = delete;
        buffer& operator=(const buffer &) = delete;

        buffer(buffer&&);
        buffer& operator=(buffer &&);
        
        void bind() const;
        void upload(const void* data, size_t size);

        size_t get_size() const;
        unsigned int native_handle() const;

    };
}
#endif