#include "input_mapper.hpp"

std::optional<Move> InputMapper::poll_move_input() {
    bool shift = IsKeyDown(KEY_LEFT_SHIFT) || IsKeyDown(KEY_RIGHT_SHIFT);
    if (IsKeyPressed(KEY_A)) return shift ? Move::Lp : Move::L;
    if (IsKeyPressed(KEY_S)) return shift ? Move::Dp : Move::D;
    if (IsKeyPressed(KEY_D)) return shift ? Move::Up : Move::U;
    if (IsKeyPressed(KEY_F)) return shift ? Move::Fp : Move::F;
    if (IsKeyPressed(KEY_J)) return shift ? Move::Rp : Move::R;
    if (IsKeyPressed(KEY_K)) return shift ? Move::Bp : Move::B;
    if (IsKeyPressed(KEY_L)) return shift ? Move::Mp : Move::M;
    if (IsKeyPressed(KEY_SEMICOLON)) return shift ? Move::Ep : Move::E;

    return std::nullopt;
}

bool InputMapper :: scramble_pressed() { return IsKeyPressed(KEY_SPACE); }
bool InputMapper :: reset_pressed() { return IsKeyPressed(KEY_N); }
bool InputMapper :: theme_next_pressed() { return IsKeyPressed(KEY_T); }
bool InputMapper :: theme_prev_pressed() { return IsKeyPressed(KEY_R) && (IsKeyDown(KEY_LEFT_SHIFT) || IsKeyDown(KEY_RIGHT_SHIFT)); }
bool InputMapper :: toogle_profile_pressed() { return IsKeyPressed(KEY_TAB); }
bool InputMapper::undo_pressed() { return IsKeyPressed(KEY_Z) && (IsKeyDown(KEY_LEFT_CONTROL) || IsKeyDown(KEY_RIGHT_CONTROL)); }
