#include "raylib.h"
#include "raymath.h"
#include "cubemodel.hpp"
#include "orbitcamera.hpp"
#include "ascii_cube.hpp"
#include "themes.hpp"
#include "progress.hpp"
#include "input_mapper.hpp"

#include <deque>
#include <string>
#include <cstdio>
#include <ctime>

struct AnimationState {
    bool active = false;
    Move move = Move::COUNT;
    float progress = 0.0f;
    static constexpr float DURATION = 0.18f;
};

static std::string FormatMs(int64_t ms) {
    if (ms < 0) return "--:--.--";
    int64_t totalCentis = ms / 10;
    int64_t minutes = totalCentis / 6000;
    int64_t seconds = (totalCentis / 100) % 60;
    int64_t centis = totalCentis % 100;
    char buf[32];
    snprintf(buf, sizeof(buf), "%02lld:%02lld.%02lld",
             (long long)minutes, (long long)seconds, (long long)centis);
    return std::string(buf);
}

int main() {
    const int screenW = 1400;
    const int screenH = 860;

    SetConfigFlags(FLAG_MSAA_4X_HINT | FLAG_WINDOW_RESIZABLE);
    InitWindow(screenW, screenH, "RUBIX_TERM // NAKZDESIGN-STYLE CUBE SIMULATOR");
    SetTargetFPS(60);
    SetExitKey(KEY_ESCAPE);

    AsciiCubeRenderer renderer;
    renderer.init();

    OrbitCamera orbitCam;
    ThemeSettings themeMgr;
    CubeModel cube;
    ProgressTracker progress("data/progress.json");
    progress.load();

    AnimationState anim;
    std::deque<std::string> moveLog;
    const size_t MAX_LOG_LINES = 14;

    bool profilePanelOpen = true;
    bool wasScrambled = false; 
    bool timerRunning = false;
    bool justSolvedBanner = false;
    float solvedBannerTimer = 0.0f;

    double solveStartTime = 0.0;
    int64_t lastSolveMs = -1;

    int moveCountThisSolve = 0;

    auto pushLog = [&](const std::string& line) {
        moveLog.push_back(line);
        while (moveLog.size() > MAX_LOG_LINES) moveLog.pop_front();
    };

    pushLog("BIOS RUBIX (TM)  COPYRIGHT TERMINAL-CUBE 2026  RESEARCH  PORT.....3");
    pushLog("SYSTEM READY. WUERFEL IM SOLVED-ZUSTAND.");
    pushLog("DRUECKE [LEERTASTE] FUER SCRAMBLE, [TAB] FUER PROFIL.");

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();
        const ThemePalettes &theme = themeMgr.Current();

        if (!anim.active) {
            auto moveOpt = InputMapper :: poll_move_input();
            if (moveOpt.has_value()) {
                anim.active = true;
                anim.move = *moveOpt;
                anim.progress = 0.0f;
            }
        }

        if (InputMapper :: scramble_pressed() && !anim.active) {
            cube.Reset();
            cube.ClearHistory();
            auto scrambleMoves = cube.Scramble(21);
            std::string line = "SCRAMBLE: ";
            for (Move m : scrambleMoves) line += MoveToString(m) + " ";
            pushLog(line);
            wasScrambled = true;
            timerRunning = true;
            solveStartTime = GetTime();
            moveCountThisSolve = 0;
            justSolvedBanner = false;
        }

        if (InputMapper :: reset_pressed() && !anim.active) {
            cube.Reset();
            cube.ClearHistory();
            pushLog("RESET: WUERFEL AUF SOLVED-ZUSTAND GESETZT.");
            wasScrambled = false;
            timerRunning = false;
            justSolvedBanner = false;
        }
        if (InputMapper:: theme_next_pressed()) themeMgr.next();
        if (InputMapper:: theme_prev_pressed()) themeMgr.prev();
        if (InputMapper:: toogle_profile_pressed()) profilePanelOpen = !profilePanelOpen;
        orbitCam.update(dt);
        if (anim.active) {
            anim.progress += dt / AnimationState::DURATION;
            if (anim.progress >= 1.0f) {
                anim.progress = 1.0f;
                cube.ApplyMove(anim.move);
                pushLog("MOVE: " + MoveToString(anim.move));
                moveCountThisSolve++;
                anim.active = false;
                anim.move = Move::COUNT;
                anim.progress = 0.0f;

                if (wasScrambled && cube.IsSolved()) {
                    timerRunning = false;
                    lastSolveMs = static_cast<int64_t>((GetTime() - solveStartTime) * 1000.0);
                    progress.record_solve(lastSolveMs);
                    pushLog("*** SOLVED *** TIME: " + FormatMs(lastSolveMs) +
                            "MOVES: " + std::to_string(moveCountThisSolve));
                    wasScrambled = false;
                    justSolvedBanner = true;
                    solvedBannerTimer = 3.0f;
                }
            }
        }
        if (justSolvedBanner) {
            solvedBannerTimer -= dt;
            if (solvedBannerTimer <= 0.0f) justSolvedBanner = false;
        }

        BeginDrawing();
        ClearBackground(theme.bg);

        int panelW = profilePanelOpen ? 280 : 0;
        int logW = 340;
        int viewportX = logW;
        int viewportW = GetScreenWidth() - logW - panelW;
        int viewportY = 70;
        int viewportH = GetScreenHeight() - viewportY - 40;

        DrawRectangle(0, 0, GetScreenWidth(), 56, theme.bg);
        DrawRectangleLines(4, 4, GetScreenWidth() - 8, 48, theme.fg);
        DrawText("RUBIX (TM)", 18, 16, 22, theme.fg);
        DrawText(TextFormat("THEME: %s", theme.name.c_str()), 220, 20, 14, theme.fgDim);

        std::time_t t = std::time(nullptr);
        std::tm* tmv = std::localtime(&t);
        char timeBuf[16];
        snprintf(timeBuf, sizeof(timeBuf), "%02d:%02d:%02d", tmv->tm_hour, tmv->tm_min, tmv->tm_sec);
        int timeW = MeasureText(timeBuf, 20);
        DrawText(timeBuf, GetScreenWidth() - timeW - 24, 18, 20, theme.fg);

        DrawText("SUMMARY", 420, 22, 16, theme.fgDim);
        DrawText("FIXED", 540, 22, 16, theme.fgDim);
        DrawText("BOOT SEQ", 640, 22, 16, theme.accent);
        DrawText("MORE+", GetScreenWidth() - 300, 22, 16, theme.fgDim);

        DrawRectangleLines(4, 60, logW - 8, GetScreenHeight() - 68, theme.fgDim);
        int logY = 72;
        for (const auto& line : moveLog) {
            std::string trimmed = line.substr(0, 46);
            DrawText(trimmed.c_str(), 14, logY, 12, theme.fg);
            logY += 16;
        }

        int cheatY = GetScreenHeight() - 210;
        DrawLine(10, cheatY - 8, logW - 14, cheatY - 8, theme.fgDim);
        DrawText("STEUERUNG", 14, cheatY, 14, theme.accent);
        const char* cheatLines[] = {
            "A S D F  = L  D  U  F",
            "J K L OE = R  B  M  E",
            "+SHIFT   = Gegenrichtung",
            "MAUS/PFEILE = Kamera",
            "LEERTASTE = Scramble",
            "N = Reset  T = Theme",
            "TAB = Profil ein/aus"
        };
        int cy = cheatY + 20;
        for (const char* l : cheatLines) {
            DrawText(l, 14, cy, 12, theme.fgDim);
            cy += 16;
        }

        DrawRectangleLines(viewportX, viewportY - 10, viewportW, viewportH + 20, theme.fgDim);

        BeginScissorMode(viewportX, viewportY, viewportW, viewportH);
        BeginMode3D(orbitCam.raycam());
        Move animMoveForRender = anim.active ? anim.move : Move::COUNT;
        renderer.draw(cube, theme, animMoveForRender, anim.progress);
        EndMode3D();
        EndScissorMode();

        std::string timerStr = "TIME  " + FormatMs(
            timerRunning ? static_cast<int64_t>((GetTime() - solveStartTime) * 1000.0) : (lastSolveMs >= 0 ? lastSolveMs : -1));
        DrawText(timerStr.c_str(), viewportX + 16, viewportY + 4, 20, timerRunning ? theme.accent : theme.fgDim);
        std::string moveCountStr = "MOVES " + std::to_string(moveCountThisSolve);
        int mcW = MeasureText(moveCountStr.c_str(), 20);
        DrawText(moveCountStr.c_str(), viewportX + viewportW - mcW - 16, viewportY + 4, 20, theme.fgDim);

        if (justSolvedBanner) {
            const char* banner = "*** SOLVED ***";
            int bw = MeasureText(banner, 40);
            int bx = viewportX + viewportW / 2 - bw / 2;
            int by = viewportY + viewportH / 2 - 20;
            DrawRectangle(bx - 20, by - 10, bw + 40, 60, Fade(theme.bg, 0.85f));
            DrawRectangleLines(bx - 20, by - 10, bw + 40, 60, theme.success);
            DrawText(banner, bx, by, 40, theme.success);
        }

        if (profilePanelOpen) {
            int px = GetScreenWidth() - panelW;
            DrawRectangleLines(px, 60, panelW - 4, GetScreenHeight() - 68, theme.fgDim);
            int py = 80;
            DrawText("PROFIL", px + 14, py, 18, theme.accent);
            py += 30;

            DrawText(TextFormat("SOLVES HEUTE: %d", progress.solves_today()), px + 14, py, 14, theme.fg);
            py += 22;
            DrawText(TextFormat("STREAK: %d TAGE", progress.current_streak_days()), px + 14, py, 14, theme.fg);
            py += 22;
            DrawText(TextFormat("BEST HEUTE: %s", FormatMs(progress.best_time_today()).c_str()), px + 14, py, 14, theme.fg);
            py += 22;
            DrawText(TextFormat("BEST GESAMT: %s", FormatMs(progress.best_time_alltime()).c_str()), px + 14, py, 14, theme.fg);
            py += 22;
            DrawText(TextFormat("SOLVES GESAMT: %d", progress.total_solves()), px + 14, py, 14, theme.fg);
            py += 34;

            DrawLine(px + 14, py, px + panelW - 18, py, theme.fgDim);
            py += 14;
            DrawText("LETZTE 7 TAGE", px + 14, py, 13, theme.fgDim);
            py += 22;

            auto last7 = progress.last_n_days(7);
            int barAreaW = panelW - 40;
            int barW = barAreaW / 7 - 4;
            int maxSolves = 1;
            for (auto& [d, s] : last7) if (s > maxSolves) maxSolves = s;
            int barBaseY = py + 90;
            for (size_t i = 0; i < last7.size(); ++i) {
                int solves = last7[i].second;
                int barH = solves == 0 ? 2 : (int)(80.0f * solves / (float)maxSolves);
                int bx2 = px + 16 + (int)i * (barW + 4);
                Color barColor = solves > 0 ? theme.accent : theme.fgDim;
                DrawRectangle(bx2, barBaseY - barH, barW, barH, barColor);
                std::string dayLabel = last7[i].first.substr(8, 2);
                int lw = MeasureText(dayLabel.c_str(), 10);
                DrawText(dayLabel.c_str(), bx2 + barW / 2 - lw / 2, barBaseY + 6, 10, theme.fgDim);
            }
        }

        DrawRectangle(0, GetScreenHeight() - 28, GetScreenWidth(), 28, theme.bg);
        DrawLine(0, GetScreenHeight() - 28, GetScreenWidth(), GetScreenHeight() - 28, theme.fgDim);
        std::string statusLine = cube.IsSolved() ? "STATUS: SOLVED" : "STATUS: UNSOLVED";
        DrawText(statusLine.c_str(), 14, GetScreenHeight() - 22, 14,
                  cube.IsSolved() ? theme.success : theme.danger);

        EndDrawing();
    }
    renderer.unload();
    CloseWindow();
    return 0;
}

