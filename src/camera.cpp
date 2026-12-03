#include "PMGL/camera.hpp"
#include "PMGL/base.hpp"

/*
===================
    PRIVATE
===================
*/
void pmgl::camera::update_view() const{
    if(is_dirty_view){
        view = trasf.get_rigid_inverse_matrix();
        is_dirty_view = false;
    }
}

void pmgl::camera::update_proj() const{
    if(is_dirty_proj){ 
        projection = glm::perspective(glm::radians(fov), aspect, near, far);
        is_dirty_proj = false;
    }
}


/*
========================
    PUBLIC
========================
*/
/*
    COSTRUCTOR
*/
pmgl::camera::camera(trasform _tras, float _aspect, float _near, float _far, float _fov) : trasf(_tras), fov(_fov), aspect(_aspect), near(_near), far(_far)
{
    set_dirty_view();
    set_dirty_proj();
}



/*
    GETTER
*/
//Trasform
const pmgl::trasform& pmgl::camera::get_trasform() const{
    return trasf;
}

//Projection
float pmgl::camera::get_aspect() const{
    return aspect;
}

float pmgl::camera::get_near() const{
    return near;
}

float pmgl::camera::get_far() const{
    return far;
}

float pmgl::camera::get_fov() const{
    return fov;
}

//FULL MATRIX
const glm::mat4& pmgl::camera::getViewProjectionMatrix() const
{
    if(is_dirty_view || is_dirty_proj){
        update_proj();
        update_view();
        view_projection_matrix = projection * view;
    }
    return view_projection_matrix;
}



/*
========================
    SETTER
========================
*/

void pmgl::camera::set_trasformation(const trasform &t){
    set_dirty_view();
    trasf = t;
}

void pmgl::camera::set_aspect(const float asp){
    set_dirty_proj();
    aspect = asp;
}

void pmgl::camera::set_near(const float n){
    set_dirty_proj();
    near = n;
}

void pmgl::camera::set_far(const float f){
    set_dirty_proj();
    far = f;

}

void pmgl::camera::set_fov(const float f){
    set_dirty_proj();
    fov = f;
}
