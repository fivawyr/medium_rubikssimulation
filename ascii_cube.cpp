#include "ascii_cube.hpp"
#include "raymath.h"
#include "rlgl.h"
#include "themes.hpp"
#include <cstdio>

static i32 StickerIndex(i32 rowAxisVal, i32 colAxisVal) {
    return (rowAxisVal + 1) * 3 + (colAxisVal + 1);
}

AsciiCubeRenderer :: AsciiCubeRenderer() {}
AsciiCubeRenderer :: ~AsciiCubeRenderer() { if (initialized_) unload(); }

void AsciiCubeRenderer :: BuildFaceletTexture(i32 colorIndex, Color base, Color bg) {
    const int SIZE = 128;
    RenderTexture2D rt = LoadRenderTexture(SIZE, SIZE);
    static const char* glyphs[6] = { "W", "Y", "G", "B", "O", "R" };
    BeginTextureMode(rt);
    ClearBackground(bg);
    DrawRectangleLines(2, 2, SIZE - 4, SIZE - 4, base);
    Font font = GetFontDefault();
    const char* g = glyphs[colorIndex];
    int cell = 16;
    for (int yy = cell; yy < SIZE - cell; yy += cell) {
        for (int xx = cell; xx < SIZE - cell; xx += cell) {
            DrawTextEx(font, g, { (float)xx, (float)yy }, 14.0f, 1.0f, base);
        }
    }
    Vector2 sz = MeasureTextEx(font, g, 48.0f, 2.0f);
    DrawTextEx(font, g, { SIZE / 2.0f - sz.x / 2.0f, SIZE / 2.0f - sz.y / 2.0f }, 48.0f, 2.0f, base);
    EndTextureMode();
    faceletTextures_[colorIndex] = rt;
}

void AsciiCubeRenderer::init() {
    for (i32 i = 0; i < 6; ++i) {
        BuildFaceletTexture(i, WHITE, BLACK);
    }
    initialized_ = true;
}

void AsciiCubeRenderer :: unload() {
    for (i32 i = 0; i < 6; ++i) UnloadRenderTexture(faceletTextures_[i]);
    initialized_ = false;
}

struct FaceletLookup {
    bool visible;
    Face face;
    i32 sticker;
};

static FaceletLookup LookupFacelet(i32 x, i32 y, i32 z, i32 dir) {
    switch (dir) {
        case 0: if (x != 1) return {false,{},0};
                return { true, Face::R, StickerIndex(-y, -z) };
        case 1: if (x != -1) return {false,{},0};
                return { true, Face::L, StickerIndex(-y, z) };
        case 2: if (y != 1) return {false,{},0};
                return { true, Face::U, StickerIndex(z, x) };
        case 3: if (y != -1) return {false,{},0};
                return { true, Face::D, StickerIndex(-z, x) };
        case 4: if (z != 1) return {false,{},0};
                return { true, Face::F, StickerIndex(-y, x) };
        case 5: if (z != -1) return {false,{},0};
                return { true, Face::B, StickerIndex(-y, -x) };
    }
    return {false,{},0};
}

static bool CubieInAnimatingLayer(i32 x, i32 y, i32 z, Move m) {
    switch (m) {
        case Move::U: case Move::Up: return y == 1;
        case Move::D: case Move::Dp: return y == -1;
        case Move::F: case Move::Fp: return z == 1;
        case Move::B: case Move::Bp: return z == -1;
        case Move::L: case Move::Lp: return x == -1;
        case Move::R: case Move::Rp: return x == 1;
        case Move::M: case Move::Mp: return x == 0;
        case Move::E: case Move::Ep: return y == 0;
        case Move::S: case Move::Sp: return z == 0;
        default: return false;
    }
}

static Vector3 MoveAxis(Move m) {
    switch (m) {
        case Move::U: case Move::Up: case Move::E: case Move::Ep: return {0,1,0};
        case Move::D: case Move::Dp: return {0,1,0};
        case Move::F: case Move::Fp: case Move::S: case Move::Sp: return {0,0,1};
        case Move::B: case Move::Bp: return {0,0,1};
        case Move::L: case Move::Lp: case Move::M: case Move::Mp: return {1,0,0};
        case Move::R: case Move::Rp: return {1,0,0};
        default: return {0,1,0};
    }
}

static float MoveSign(Move m) {
    switch (m) {
        case Move::R: return -1; case Move::Rp: return 1;
        case Move::L: return 1;  case Move::Lp: return -1;
        case Move::U: return -1; case Move::Up: return 1;
        case Move::D: return 1;  case Move::Dp: return -1;
        case Move::F: return -1; case Move::Fp: return 1;
        case Move::B: return 1;  case Move::Bp: return -1;
        case Move::M: return 1;  case Move::Mp: return -1;
        case Move::E: return 1;  case Move::Ep: return -1;
        case Move::S: return -1; case Move::Sp: return 1;
        default: return 1;
    }
}

void AsciiCubeRenderer :: DrawCubie(Vector3 pos, const CubeModel& cube, int x, int y, int z, const ThemePalettes &theme, Move animatingMove, float animAngle) {
    const float cubieSize = 0.92f;
    const float half = cubieSize / 2.0f;
    bool animatingThis = (animatingMove != Move::COUNT) && CubieInAnimatingLayer(x, y, z, animatingMove);
    rlPushMatrix();
    if (animatingThis) {
        Vector3 axis = MoveAxis(animatingMove);
        float angle = animAngle * MoveSign(animatingMove);
        rlRotatef(angle * RAD2DEG, axis.x, axis.y, axis.z);
    }
    rlTranslatef(pos.x, pos.y, pos.z);
    DrawCubeWires({0,0,0}, cubieSize, cubieSize, cubieSize, theme.fgDim);
    DrawCube({0,0,0}, cubieSize * 0.98f, cubieSize * 0.98f, cubieSize * 0.98f, theme.bg);
    for (i32 dir = 0; dir < 6; ++dir) {
        FaceletLookup lk = LookupFacelet(x, y, z, dir);
        if (!lk.visible) continue;
        Color stickerColor = theme.facelets[static_cast<i32>(cube.GetFacelet(lk.face, lk.sticker))];

        Vector3 normal{0,0,0};
        switch (dir) {
            case 0: normal = {1,0,0}; break;  case 1: normal = {-1,0,0}; break;
            case 2: normal = {0,1,0}; break;  case 3: normal = {0,-1,0}; break;
            case 4: normal = {0,0,1}; break;  case 5: normal = {0,0,-1}; break;
        }
        Vector3 center = Vector3Scale(normal, half + 0.005f);
        float w = (normal.x != 0) ? 0.06f : cubieSize * 0.82f;
        float h = (normal.y != 0) ? 0.06f : cubieSize * 0.82f;
        float d = (normal.z != 0) ? 0.06f : cubieSize * 0.82f;
        DrawCube(center, w, h, d, stickerColor);
        DrawCubeWires(center, w, h, d, theme.bg);
    }

    rlPopMatrix();
}

void AsciiCubeRenderer :: draw(const CubeModel& cube, const ThemePalettes &theme, Move animatingMove, float animProgress) {
    float animAngle = animProgress * (PI / 2.0f);

    for (int x = -1; x <= 1; ++x)
        for (int y = -1; y <= 1; ++y)
            for (int z = -1; z <= 1; ++z) {
                if (x == 0 && y == 0 && z == 0) continue;
                Vector3 pos = { (float)x * 1.02f, (float)y * 1.02f, (float)z * 1.02f };
                DrawCubie(pos, cube, x, y, z, theme, animatingMove, animAngle);
            }
}

