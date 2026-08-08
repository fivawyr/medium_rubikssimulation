#pragma once
#include <raylib.h>
#include <raymath.h>
#include <cstdint>

typedef int32_t i32;
typedef float f32;

class OrbitCamera {
    public:
        OrbitCamera();
        void update(f32 dt);
        Camera3D &raycam() {return camera_;}
        f32 yaw() const {return yaw_;}
        f32 pitch() const {return pitch_;}
    
    private: 
        Camera3D camera_{};
        f32 yaw_ = 45.0f * DEG2RAD; //DEG2RAD = angle from ° to radians PI/180.0f
        f32 pitch_ = 35.0f * DEG2RAD;
        f32 distance_ = 9.0f;
        Vector2 lastMouse_{};
        bool dragging_ = false;

};
