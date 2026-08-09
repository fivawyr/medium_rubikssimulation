#include "ascii_cube.hpp"
#include "raylib.h"
#include "raymath.h"
#include "rlgl.h"
#include <cstdio>

struct FaceletLookup {
    bool visible; 
    Face face; 
    i32 sticker;
};

static i32 sticker_index(i32 rowAxisVal, i32 colAxisVal) {
    return (rowAxisVal + 1) * 3 + (colAxisVal + 1);
}

AsciiCubeRenderer :: AsciiCubeRenderer() {}
AsciiCubeRenderer :: ~AsciiCubeRenderer() { if (initialized_) unload(); }

void AsciiCubeRenderer :: BuildFaceletTexture(i32 colorIndex, Color base, Color bg) {
    const i32 SIZE = 128;
    RenderTexture2D rt = LoadRenderTexture(SIZE, SIZE);
    static const char* letters[6] = {"W", "Y", "G", "B", "O", "R"};
    BeginTextureMode(rt);
    ClearBackground(bg);
    DrawRectangleLines(2, 2, SIZE - 4, SIZE - 4, base);
    Font font = GetFontDefault();
    const char* l = letters[colorIndex];
    i32 cell = 16;
    for (i32 yy = cell; yy < SIZE - cell; yy += cell) 
        for (i32 xx = cell; xx < SIZE - cell; xx += cell) {
            DrawTextEx(font, l, {f32(xx), f32(yy)}, 14.0f, 1.0f, base);
        }
        
    Vector2 sz = MeasureTextEx(font, l, 48.0f, 2.0f);
    DrawTextEx(font, l, {SIZE / 2.0f - sz.x / 2.0f, SIZE / 2.0f - sz.y / 2.0f}, 48.0f, 2.0f, base);
    EndTextureMode();
    faceletTextures_[colorIndex] = rt;

}

 void AsciiCubeRenderer :: init() {
     for (i32 i = 0; i < 6; ++i) {
         BuildFaceletTexture(i, WHITE, BLACK);
     }
     initialized_ = true;
 }

void AsciiCubeRenderer :: unload() {
    for (i32 i = 0; i < 6; ++i) initialized_ = false; 
}

static FaceletLookup FaceletLookup(i32 x, i32 y, i32 z, i32 dir) {
    switch (dir) {
        case 0: if (x != 1) return {false, {}, 0};
                    return {true, Face::R, case}
        case 1: if (x != -1) return {}


    }
}
