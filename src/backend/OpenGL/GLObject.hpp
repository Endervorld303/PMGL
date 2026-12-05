#ifndef PMGL_GL_OBJECT_HPP
#define PMGL_GL_OBJECT_HPP
#include <utility>

namespace pmgl::OpenGL{
    template <typename Policy>
    class GLObject{
        private:
        unsigned int _id = 0;

        public:
        GLObject(){
            Policy::create(_id);
        }
        ~GLObject(){
            if(_id != 0){
                Policy::destroy(_id);
            }
        }

        GLObject(const GLObject&) = delete;
        GLObject& operator=(const GLObject&) = delete;

        GLObject(GLObject&& o) noexcept : _id(std::exchange(o._id, 0)){}
        GLObject& operator=(GLObject&& o) noexcept{
            if(this != &o){
                if(_id != 0){
                    Policy::destroy(_id);
                }
                _id = std::exchange(o._id, 0);
            }
            return (*this);
        }

        unsigned int id() const{
            return _id;
        }
    };
}
#endif