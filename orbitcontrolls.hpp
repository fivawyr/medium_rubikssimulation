#include "orbitcamera.hpp"
#include "raylib.h"
#include <cmath>
#include <algorithm>
using namespace std;


OrbitCamera :: OrbitCamera() {
    camera_.target = { 0.0f, 0.0f, 0.0f };
    camera_.up = { 0.0f, 1.0f, 0.0f };
    camera_.fovy = 45.0f;
    camera_.projection = CAMERA_PERSPECTIVE;
}
 
void OrbitCamera :: update(f32 dt) {
    const f32 rotSpeedKeys = 1.6f;
    const f32 rotSpeedMouse = 0.005f;
    if (IsKeyDown(KEY_RIGHT)) yaw_ += rotSpeedKeys * dt;
    if (IsKeyDown(KEY_LEFT)) yaw_ -= rotSpeedKeys * dt;
    if (IsKeyDown(KEY_UP)) pitch_ += rotSpeedKeys * dt;
    if (IsKeyDown(KEY_DOWN)) pitch_ -= rotSpeedKeys * dt;
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        dragging_ = true;
        lastMouse_ = GetMousePosition();
    }
    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) dragging_ = false;
    if (dragging_)  {
        Vector2 curr = GetMousePosition();
        Vector2 delta = { curr.x - lastMouse_.x, curr.y - lastMouse_.y};
        yaw_ += delta.x * rotSpeedKeys;
        pitch_ += delta.y * rotSpeedKeys;
        lastMouse_ = curr;
    }
    f32 wheel = GetMouseWheelMove();
    if (wheel != 0.0f) {
        distance_ -= wheel * 0.6f; 
        distance_ = clamp(distance_, 5.5f, 16.0f);
    }
    const f32 maxPitch = 89.0f * DEG2RAD;
    pitch_ = clamp(pitch_, -maxPitch, maxPitch);
    f32 x = distance_ * cosf(pitch_) * sinf(yaw_);
    f32 y = distance_ * sinf(pitch_);
    f32 z = distance_ * cosf(pitch_) * cosf(yaw_);
    camera_.position = {x, y, z};
    
}
