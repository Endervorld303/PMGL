#ifndef PMGL_BUFFER_H
#define PMGL_BUFFER_H
#include <cstddef>
#include <memory>
#include <span>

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
        void upload(std::span<const std::byte> data);

        size_t get_size() const;
        unsigned int native_handle() const;

    };
}
#endif