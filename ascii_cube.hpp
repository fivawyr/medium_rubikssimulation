#pragma once
#include "raylib.h"
#include "cubemodel.hpp"
#include "themes.hpp"

class AsciiCubeRenderer {
    public: 
        AsciiCubeRenderer();
        ~AsciiCubeRenderer(); 
        void init();
        void unload();
        void draw(const CubeModel &cube, const ThemePalettes &theme, Move animatingMove, float animProgress);

    private: 

    RenderTexture2D faceletTextures_[6];
    bool initialized_ = false;
 
    void BuildFaceletTexture(int colorIndex, Color base, Color bg);
    void DrawCubie(Vector3 pos, const CubeModel &cube, i32 x, i32 y, i32 z,
                    const ThemePalettes &theme, Move animatingMove, f32 animAngle);
};
