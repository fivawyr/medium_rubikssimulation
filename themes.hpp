#pragma once
#include "orbitcamera.hpp"
#include "raylib.h"
#include <vector>
#include <string>
using namespace std;

struct ThemePalettes {
    string name;
    Color bg; 
    Color fg;
    Color fgDim; 
    Color accent;
    Color glow;
    Color danger;
    Color success;
    Color facelets[6];
};

class ThemeSettings {
    public:
        ThemeSettings();
        void Next();
        void Prev();
        const ThemePalettes &Current() {return palettes_[idx_];}

    private: 
        vector<ThemePalettes> palettes_;
        i32 idx_ = 0;
};
