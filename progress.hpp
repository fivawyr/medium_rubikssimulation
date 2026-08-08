#pragma once
#include <string>
#include <vector>
#include <map>
#include <cstdint>

using namespace std;
typedef int32_t i32;
typedef int64_t i64;
typedef float f32;

struct DaySolveRecord {
    i32 solves {0};
    i64 bestMs = -1; 
    vector<i64> timesMs;
};

class ProgressTracker {
    public: 
        explicit ProgressTracker(const string &filepath_);
        void load(); 
        void save() const; 
        void record_solve(i64 durationMs);
        i32 solves_today() const;
        i64 best_time_today() const;
        i64 best_time_alltime() const;
        i32 total_solves() const;
        i32 current_streak_days() const;
        vector<pair<string, i32>> last_n_days(i32 n) const;

    private: 
        string filepath_;
        map<string, DaySolveRecord> days_;
        i32 totalSolves_ {0};
        static string TodayKey();
        static string DateKeyOffset(i32 daysAgo);
};
