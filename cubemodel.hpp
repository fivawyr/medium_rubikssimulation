#pragma once
#include <array>
#include <string>
#include <vector>
#include <cstdint>

typedef uint8_t u8;
using namespace std;

enum class CubeColor : u8 {
    White = 0,
    Yellow = 1,
    Green = 2,
    Blue = 3,
    Orange = 4,
    Red = 5,
    None = 6
};

enum class Face : u8 {
    U = 0, D = 1, F = 2, B = 3, L = 4, R = 5
};

enum class Move : u8 {
    U, Up, D, Dp, F, Fp, B, Bp, L, Lp, R, Rp,
    M, Mp, E, Ep, S, Sp,
    COUNT
};

string MoveToString(Move m);
Move MoveInverse(Move m);

class CubeModel {
public:
    CubeModel();
    void Reset();
    void ApplyMove(Move m);
    void ApplyMoveSequence(const std::vector<Move>& moves);
    vector<Move> Scramble(int length = 21, uint32_t seed = 0);
    bool IsSolved() const;
    CubeColor GetFacelet(Face face, int sticker) const;
    const array<array<CubeColor, 9>, 6>& RawState() const { return faces_; }

    const vector<Move>& History() const { return history_; }
    void ClearHistory() { history_.clear(); }

private:
    std::array<std::array<CubeColor, 9>, 6> faces_;
    std::vector<Move> history_;

    void RotateFaceCW(Face f);
    void RotateFaceCCW(Face f);
    void CycleEdges(std::array<CubeColor*, 3> a, std::array<CubeColor*, 3> b,
                     std::array<CubeColor*, 3> c, std::array<CubeColor*, 3> d);
};

