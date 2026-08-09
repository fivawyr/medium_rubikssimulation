#include "cubemodel.hpp"
#include <random>
#include <algorithm>
#include <stdexcept>

typedef int32_t i32;

static constexpr i32 F_U = 0, F_D = 1, F_F = 2, F_B = 3, F_L = 4, F_R = 5;

std::string MoveToString(Move m) {
    switch (m) {
        case Move::U: return "U";   case Move::Up: return "U'";
        case Move::D: return "D";   case Move::Dp: return "D'";
        case Move::F: return "F";   case Move::Fp: return "F'";
        case Move::B: return "B";   case Move::Bp: return "B'";
        case Move::L: return "L";   case Move::Lp: return "L'";
        case Move::R: return "R";   case Move::Rp: return "R'";
        case Move::M: return "M";   case Move::Mp: return "M'";
        case Move::E: return "E";   case Move::Ep: return "E'";
        case Move::S: return "S";   case Move::Sp: return "S'";
        default: return "?";
    }
}

Move MoveInverse(Move m) {
    switch (m) {
        case Move::U: return Move::Up; case Move::Up: return Move::U;
        case Move::D: return Move::Dp; case Move::Dp: return Move::D;
        case Move::F: return Move::Fp; case Move::Fp: return Move::F;
        case Move::B: return Move::Bp; case Move::Bp: return Move::B;
        case Move::L: return Move::Lp; case Move::Lp: return Move::L;
        case Move::R: return Move::Rp; case Move::Rp: return Move::R;
        case Move::M: return Move::Mp; case Move::Mp: return Move::M;
        case Move::E: return Move::Ep; case Move::Ep: return Move::E;
        case Move::S: return Move::Sp; case Move::Sp: return Move::S;
        default: return m;
    }
}

CubeModel::CubeModel() { Reset(); }

void CubeModel::Reset() {
    for (i32 f = 0; f < 6; ++f)
        faces_[f].fill(static_cast<CubeColor>(f));
    history_.clear();
}

CubeColor CubeModel::GetFacelet(Face face, i32 sticker) const {
    return faces_[static_cast<i32>(face)][sticker];
}

void CubeModel::RotateFaceCW(Face f) {
    auto &s = faces_[static_cast<i32>(f)];
    array<CubeColor, 9> t = s;
    s[0]=t[6]; s[1]=t[3]; s[2]=t[0];
    s[3]=t[7]; s[4]=t[4]; s[5]=t[1];
    s[6]=t[8]; s[7]=t[5]; s[8]=t[2];
}

void CubeModel::RotateFaceCCW(Face f) {
    RotateFaceCW(f); RotateFaceCW(f); RotateFaceCW(f);
}

void CubeModel::CycleEdges(std::array<CubeColor*, 3> a, std::array<CubeColor*, 3> b,
                            std::array<CubeColor*, 3> c, std::array<CubeColor*, 3> d){
    CubeColor tmp[3] = { *a[0], *a[1], *a[2] };
    for (i32 i = 0; i < 3; ++i) *a[i] = *d[i];
    for (i32 i = 0; i < 3; ++i) *d[i] = *c[i];
    for (i32 i = 0; i < 3; ++i) *c[i] = *b[i];
    for (i32 i = 0; i < 3; ++i) *b[i] = tmp[i];
}

void CubeModel::ApplyMove(Move m) {
    auto& U = faces_[F_U]; auto& D = faces_[F_D];
    auto& F = faces_[F_F]; auto& B = faces_[F_B];
    auto& L = faces_[F_L]; auto& R = faces_[F_R];

    switch (m) {
        case Move::U: {
            RotateFaceCW(Face::U);
            CycleEdges({&F[0],&F[1],&F[2]}, {&L[0],&L[1],&L[2]},
                       {&B[0],&B[1],&B[2]}, {&R[0],&R[1],&R[2]});
            break;
        }
        case Move::Up: {
            RotateFaceCCW(Face::U);
            CycleEdges({&F[0],&F[1],&F[2]}, {&R[0],&R[1],&R[2]},
                       {&B[0],&B[1],&B[2]}, {&L[0],&L[1],&L[2]});
            break;
        }
        case Move::D: {
            RotateFaceCW(Face::D);
            CycleEdges({&F[6],&F[7],&F[8]}, {&R[6],&R[7],&R[8]},
                       {&B[6],&B[7],&B[8]}, {&L[6],&L[7],&L[8]});
            break;
        }
        case Move::Dp: {
            RotateFaceCCW(Face::D);
            CycleEdges({&F[6],&F[7],&F[8]}, {&L[6],&L[7],&L[8]},
                       {&B[6],&B[7],&B[8]}, {&R[6],&R[7],&R[8]});
            break;
        }
        case Move::F: {
            RotateFaceCW(Face::F);
            CycleEdges({&U[6],&U[7],&U[8]}, {&R[0],&R[3],&R[6]},
                       {&D[2],&D[1],&D[0]}, {&L[8],&L[5],&L[2]});
            break;
        }
        case Move::Fp: {
            RotateFaceCCW(Face::F);
            CycleEdges({&U[6],&U[7],&U[8]}, {&L[8],&L[5],&L[2]},
                       {&D[2],&D[1],&D[0]}, {&R[0],&R[3],&R[6]});
            break;
        }
        case Move::B: {
            RotateFaceCW(Face::B);
            CycleEdges({&U[0],&U[1],&U[2]}, {&L[6],&L[3],&L[0]},
                       {&D[8],&D[7],&D[6]}, {&R[2],&R[5],&R[8]});
            break;
        }
        case Move::Bp: {
            RotateFaceCCW(Face::B);
            CycleEdges({&U[0],&U[1],&U[2]}, {&R[2],&R[5],&R[8]},
                       {&D[8],&D[7],&D[6]}, {&L[6],&L[3],&L[0]});
            break;
        }
        case Move::L: {
            RotateFaceCW(Face::L);
            CycleEdges({&U[0],&U[3],&U[6]}, {&F[0],&F[3],&F[6]},
                       {&D[0],&D[3],&D[6]}, {&B[8],&B[5],&B[2]});
            break;
        }
        case Move::Lp: {
            RotateFaceCCW(Face::L);
            CycleEdges({&U[0],&U[3],&U[6]}, {&B[8],&B[5],&B[2]},
                       {&D[0],&D[3],&D[6]}, {&F[0],&F[3],&F[6]});
            break;
        }
        case Move::R: {
            RotateFaceCW(Face::R);
            CycleEdges({&U[2],&U[5],&U[8]}, {&B[6],&B[3],&B[0]},
                       {&D[2],&D[5],&D[8]}, {&F[2],&F[5],&F[8]});
            break;
        }
        case Move::Rp: {
            RotateFaceCCW(Face::R);
            CycleEdges({&U[2],&U[5],&U[8]}, {&F[2],&F[5],&F[8]},
                       {&D[2],&D[5],&D[8]}, {&B[6],&B[3],&B[0]});
            break;
        }
        case Move::M: {
            CycleEdges({&U[1],&U[4],&U[7]}, {&F[1],&F[4],&F[7]},
                       {&D[1],&D[4],&D[7]}, {&B[7],&B[4],&B[1]});
            break;
        }
        case Move::Mp: {
            CycleEdges({&U[1],&U[4],&U[7]}, {&B[7],&B[4],&B[1]},
                       {&D[1],&D[4],&D[7]}, {&F[1],&F[4],&F[7]});
            break;
        }
        case Move::E: {
            CycleEdges({&F[3],&F[4],&F[5]}, {&R[3],&R[4],&R[5]},
                       {&B[3],&B[4],&B[5]}, {&L[3],&L[4],&L[5]});
            break;
        }
        case Move::Ep: {
            CycleEdges({&F[3],&F[4],&F[5]}, {&L[3],&L[4],&L[5]},
                       {&B[3],&B[4],&B[5]}, {&R[3],&R[4],&R[5]});
            break;
        }
        case Move::S: {
            CycleEdges({&U[3],&U[4],&U[5]}, {&R[1],&R[4],&R[7]},
                       {&D[5],&D[4],&D[3]}, {&L[7],&L[4],&L[1]});
            break;
        }
        case Move::Sp: {
            CycleEdges({&U[3],&U[4],&U[5]}, {&L[7],&L[4],&L[1]},
                       {&D[5],&D[4],&D[3]}, {&R[1],&R[4],&R[7]});
            break;
        }
        default: break;
    }
    history_.push_back(m);
}

void CubeModel::ApplyMoveSequence(const vector<Move>& moves) {
    for (Move m : moves) ApplyMove(m);
}

bool CubeModel::IsSolved() const {
    for (i32 f = 0; f < 6; ++f) {
        CubeColor c0 = faces_[f][0];
        for (i32 i = 1; i < 9; ++i)
            if (faces_[f][i] != c0) return false;
    }
    return true;
}

std::vector<Move> CubeModel::Scramble(i32 length, uint32_t seed) {
    static const array<Move, 12> base = {
        Move::U, Move::Up, Move::D, Move::Dp, Move::F, Move::Fp,
        Move::B, Move::Bp, Move::L, Move::Lp, Move::R, Move::Rp
    };
    auto axisOf = [](Move m) -> i32 {
        switch (m) {
            case Move::U: case Move::Up: case Move::D: case Move::Dp: return 0;
            case Move::F: case Move::Fp: case Move::B: case Move::Bp: return 1;
            default: return 2;
        }
    };
    mt19937 rng(seed == 0 ? random_device{}() : seed);
    uniform_int_distribution<i32> dist(0, 11);
    vector<Move> seq;
    seq.reserve(length);
    i32 lastAxis = -1;
    while (static_cast<i32>(seq.size()) < length) {
        Move m = base[dist(rng)];
        i32 ax = axisOf(m);
        if (ax == lastAxis) continue;
        seq.push_back(m);
        lastAxis = ax;
    }
    ApplyMoveSequence(seq);
    return seq;
}

