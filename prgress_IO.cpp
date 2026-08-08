#include "progress.hpp"
#include <fstream>
#include <sstream>
#include <ctime>
#include <iomanip>
#include <algorithm>
#include <cctype>

using namespace std;

ProgressTracker::ProgressTracker(const string &filepath) : filepath_(filepath) {}

string ProgressTracker :: TodayKey() {
    time_t t = time(nullptr);
    tm tmv{};
#if defined(_WIN32)
    localtime_s(&tmv, &t);
#else
    localtime_r(&t, &tmv); // UNIX
#endif
    ostringstream oss;
    oss << std::put_time(&tmv, "%Y-%m-%d");
    return oss.str();
}

string ProgressTracker :: DateKeyOffset(int daysAgo) {
    time_t t = time(nullptr) - static_cast<time_t>(daysAgo) * 86400;
    tm tmv{};
#if defined(_WIN32)
    localtime_s(&tmv, &t);
#else
    localtime_r(&t, &tmv);
#endif
    ostringstream oss;
    oss << put_time(&tmv, "%Y-%m-%d");
    return oss.str();
}

namespace { // json reader, copied this!
    void SkipWs(const std::string& s, size_t& i) {
        while (i < s.size() && std::isspace(static_cast<unsigned char>(s[i]))) ++i;
    }
    bool Expect(const std::string& s, size_t& i, char c) {
        SkipWs(s, i);
        if (i < s.size() && s[i] == c) { ++i; return true; }
        return false;
    }
    std::string ParseString(const std::string& s, size_t& i) {
        SkipWs(s, i);
        std::string out;
        if (i >= s.size() || s[i] != '"') return out;
        ++i;
        while (i < s.size() && s[i] != '"') {
            if (s[i] == '\\' && i + 1 < s.size()) { ++i; }
            out += s[i]; ++i;
        }
        if (i < s.size()) ++i;
        return out;
    }
    long long ParseInt(const std::string& s, size_t& i) {
        SkipWs(s, i);
        size_t start = i;
        if (i < s.size() && (s[i] == '-' || s[i] == '+')) ++i;
        while (i < s.size() && std::isdigit(static_cast<unsigned char>(s[i]))) ++i;
        if (start == i) return 0;
        return std::stoll(s.substr(start, i - start));
    }
}

void ProgressTracker::load() {
    days_.clear();
    totalSolves_ = 0;

    std::ifstream in(filepath_);
    if (!in.is_open()) return;

    std::ostringstream buf;
    buf << in.rdbuf();
    std::string s = buf.str();
    size_t i = 0;

    if (!Expect(s, i, '{')) return;
    SkipWs(s, i);
    while (i < s.size() && s[i] != '}') {
        std::string key = ParseString(s, i);
        if (!Expect(s, i, ':')) break;

        if (key == "total_solves") {
            totalSolves_ = static_cast<int>(ParseInt(s, i));
        } else if (key == "days") {
            if (Expect(s, i, '{')) {
                SkipWs(s, i);
                while (i < s.size() && s[i] != '}') {
                    std::string dateKey = ParseString(s, i);
                    if (!Expect(s, i, ':')) break;
                    DaySolveRecord rec;
                    if (Expect(s, i, '{')) {
                        SkipWs(s, i);
                        while (i < s.size() && s[i] != '}') {
                            std::string fkey = ParseString(s, i);
                            if (!Expect(s, i, ':')) break;
                            if (fkey == "solves") {
                                rec.solves = static_cast<int>(ParseInt(s, i));
                            } else if (fkey == "best_ms") {
                                rec.bestMs = ParseInt(s, i);
                            } else if (fkey == "times_ms") {
                                if (Expect(s, i, '[')) {
                                    SkipWs(s, i);
                                    while (i < s.size() && s[i] != ']') {
                                        rec.timesMs.push_back(ParseInt(s, i));
                                        SkipWs(s, i);
                                        if (i < s.size() && s[i] == ',') { ++i; SkipWs(s, i); }
                                    }
                                    if (i < s.size()) ++i; // ]
                                }
                            }
                            SkipWs(s, i);
                            if (i < s.size() && s[i] == ',') { ++i; SkipWs(s, i); }
                        }
                        if (i < s.size()) ++i; // }
                    }
                    days_[dateKey] = rec;
                    SkipWs(s, i);
                    if (i < s.size() && s[i] == ',') { ++i; SkipWs(s, i); }
                }
                if (i < s.size()) ++i; // }
            }
        }
        SkipWs(s, i);
        if (i < s.size() && s[i] == ',') { ++i; SkipWs(s, i); }
    }
}

void ProgressTracker::save() const {
    std::ostringstream oss;
    oss << "{\n  \"days\": {\n";
    size_t n = days_.size(), idx = 0;
    for (const auto& [date, rec] : days_) {
        oss << "    \"" << date << "\": { \"solves\": " << rec.solves
            << ", \"best_ms\": " << rec.bestMs << ", \"times_ms\": [";
        for (size_t k = 0; k < rec.timesMs.size(); ++k) {
            oss << rec.timesMs[k];
            if (k + 1 < rec.timesMs.size()) oss << ", ";
        }
        oss << "] }";
        if (++idx < n) oss << ",";
        oss << "\n";
    }
    oss << "  },\n  \"total_solves\": " << totalSolves_ << "\n}\n";

    std::ofstream out(filepath_, std::ios::trunc);
    out << oss.str();
}

void ProgressTracker::record_solve(int64_t durationMs) {
    std::string key = TodayKey();
    auto& rec = days_[key];
    rec.solves += 1;
    rec.timesMs.push_back(durationMs);
    if (rec.bestMs < 0 || durationMs < rec.bestMs) rec.bestMs = durationMs;
    totalSolves_ += 1;
    save();
}

int ProgressTracker::solves_today() const {
    auto it = days_.find(TodayKey());
    return it == days_.end() ? 0 : it->second.solves;
}

int64_t ProgressTracker::best_time_today() const {
    auto it = days_.find(TodayKey());
    return (it == days_.end() || it->second.bestMs < 0) ? -1 : it->second.bestMs;
}

int64_t ProgressTracker::best_time_alltime() const {
    int64_t best = -1;
    for (const auto& [date, rec] : days_) {
        if (rec.bestMs >= 0 && (best < 0 || rec.bestMs < best)) best = rec.bestMs;
    }
    return best;
}

int ProgressTracker::total_solves() const { return totalSolves_; }

int ProgressTracker::current_streak_days() const {
    int streak = 0;
    for (int d = 0; ; ++d) {
        std::string key = DateKeyOffset(d);
        auto it = days_.find(key);
        bool hasSolve = (it != days_.end() && it->second.solves > 0);
        if (d == 0) {
            if (hasSolve) { streak++; continue; }
            else continue;
        }
        if (hasSolve) streak++;
        else break;
    }
    return streak;
}

std::vector<std::pair<std::string, int>> ProgressTracker::last_n_days(int n) const {
    std::vector<std::pair<std::string, int>> result;
    for (int d = n - 1; d >= 0; --d) {
        std::string key = DateKeyOffset(d);
        auto it = days_.find(key);
        int solves = (it == days_.end()) ? 0 : it->second.solves;
        result.emplace_back(key, solves);
    }
    return result;
}
