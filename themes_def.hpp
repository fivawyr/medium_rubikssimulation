#include "themes.hpp"

ThemeSettings :: ThemeSettings() {
    palettes_.push_back(ThemePalettes{
        "PHOSPHOR",
        Color{5, 8, 5, 255},
        Color{80, 255, 130, 255},
        Color{40, 130, 70, 255},
        Color{170, 255, 200, 255},
        Color{80, 255, 130, 60},
        Color{255, 90, 90, 255},
        Color{120, 255, 160, 255},
        {
            Color{220, 255, 235, 255},
            Color{225, 255, 90, 255},
            Color{80, 255, 130, 255},
            Color{90, 210, 255, 255},
            Color{255, 170, 60, 255},
            Color{255, 90, 90, 255},
        }
    });
    palettes_.push_back(ThemePalettes{
        "CYAN BIOS",
        Color{4, 10, 12, 255},
        Color{110, 245, 235, 255},
        Color{45, 130, 125, 255},
        Color{200, 255, 250, 255},
        Color{110, 245, 235, 55},
        Color{255, 100, 130, 255},
        Color{140, 255, 210, 255},
        {
            Color{230, 255, 253, 255},
            Color{240, 235, 120, 255},
            Color{100, 255, 190, 255},
            Color{110, 245, 235, 255},
            Color{255, 170, 90, 255},
            Color{255, 100, 130, 255},
        }
    });

    palettes_.push_back(ThemePalettes{ 
        "AMBER",
        Color{10, 6, 2, 255},
        Color{255, 176, 60, 255},
        Color{150, 100, 30, 255},
        Color{255, 220, 150, 255},
        Color{255, 176, 60, 55},
        Color{255, 90, 70, 255},
        Color{255, 210, 110, 255},
        {
            Color{255, 235, 210, 255},
            Color{255, 220, 90, 255},
            Color{200, 190, 60, 255},
            Color{200, 150, 80, 255},
            Color{255, 150, 40, 255},
            Color{255, 90, 70, 255},
        }
    });
    palettes_.push_back(ThemePalettes{
        "MAGENTA",
        Color{8, 4, 12, 255},
        Color{255, 130, 220, 255},
        Color{140, 70, 130, 255},
        Color{220, 190, 255, 255},
        Color{255, 130, 220, 55},
        Color{255, 90, 90, 255},
        Color{170, 255, 190, 255},
        {
            Color{245, 235, 255, 255},
            Color{255, 235, 120, 255},
            Color{140, 255, 190, 255},
            Color{140, 190, 255, 255},
            Color{255, 170, 130, 255},
            Color{255, 110, 140, 255},
        }
    });
}

void ThemeSettings :: Next() { idx_ = (idx_ + 1) % static_cast<i32>(palettes_.size()); }
void ThemeSettings :: Prev() { idx_ = (idx_ - 1 + static_cast<i32>(palettes_.size())) % static_cast<int>(palettes_.size()); }
