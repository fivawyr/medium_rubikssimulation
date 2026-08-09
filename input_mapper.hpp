#pragma once
#include "raylib.h"
#include "cubemodel.hpp"
#include <optional>
using namespace std;

class InputMapper {
    public: 
        static optional<Move> poll_move_input();
        static bool scramble_pressed();
        static bool reset_pressed();
        static bool theme_next_pressed();
        static bool theme_prev_pressed();
        static bool toogle_profile_pressed();
        static bool undo_pressed();
};
