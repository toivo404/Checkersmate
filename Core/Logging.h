#pragma once
#include <cstdint>
#include <vector>
#include <string>
#include <fstream>

struct GameLogEntry {
    uint8_t player;
    uint16_t moveIndex;
    uint16_t legalMoveCount;
};

struct GameLog {
    uint64_t seed = 0;
    std::vector<GameLogEntry> entries;
    void append(uint8_t player, uint16_t moveIndex, uint16_t legalCount) {
        entries.push_back(GameLogEntry{player, moveIndex, legalCount});
    }
    bool write_to_file(const std::string& path) const {
        std::ofstream ofs(path);
        if (!ofs) return false;
        ofs << seed << "\n";
        for (auto &e : entries) {
            ofs << int(e.player) << " " << e.moveIndex << " " << e.legalMoveCount << "\n";
        }
        return true;
    }
    bool read_from_file(const std::string& path) {
        entries.clear();
        std::ifstream ifs(path);
        if (!ifs) return false;
        ifs >> seed;
        while (ifs) {
            int p; unsigned m,c;
            ifs >> p >> m >> c;
            if (!ifs) break;
            entries.push_back(GameLogEntry{uint8_t(p), uint16_t(m), uint16_t(c)});
        }
        return true;
    }
};
