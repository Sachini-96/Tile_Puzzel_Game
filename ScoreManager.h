#pragma once
#include <string>
#include <vector>
#include <fstream>
#include <algorithm>
#include <iostream>
#include <iomanip>

//  ScoreEntry — one leaderboard record

struct ScoreEntry {
    std::string name;
    int         score;
    int         moves;
    std::string difficulty;
};

//  ScoreManager — file I/O for high scores

class ScoreManager {
    static constexpr const char* FILE_PATH = "scores.csv";
    std::vector<ScoreEntry> entries;

public:
    ScoreManager() { load(); }

    void add(const ScoreEntry& e) {
        entries.push_back(e);
        std::sort(entries.begin(), entries.end(),
            [](const ScoreEntry& a, const ScoreEntry& b){ return a.score > b.score; });
        if (entries.size() > 10) entries.resize(10);
        save();
    }

    const std::vector<ScoreEntry>& getAll() const { return entries; }

    void printLeaderboard() const {
        std::cout << "\n+------+--------------------+--------+----------+-------+\n";
        std::cout <<   "| Rank | Name               | Score  | Level    | Moves |\n";
        std::cout <<   "+------+--------------------+--------+----------+-------+\n";

        if (entries.empty()) {
            std::cout << "|              No scores yet!                         |\n";
        } else {
            int rank = 1;
            for (const auto& e : entries) {
                std::cout << "| "
                          << std::left  << std::setw(4)  << rank++       << " | "
                          << std::left  << std::setw(18) << e.name        << " | "
                          << std::right << std::setw(6)  << e.score       << " | "
                          << std::left  << std::setw(8)  << e.difficulty  << " | "
                          << std::right << std::setw(5)  << e.moves       << " |\n";
            }
        }
        std::cout << "+------+--------------------+--------+----------+-------+\n";
    }

private:
    void save() const {
        std::ofstream f(FILE_PATH);

        if (!f.is_open()) {
            std::cout << "Error opening file!\n";
            return;
        }

        // Write CSV header
        f << "Name,Score,Moves,Level\n";

        for (const auto& e : entries){
            f << e.name << ','
              << e.score << ','
              << e.moves << ','
              << e.difficulty << '\n';
        }

        f.close();
    }

    void load() {
        entries.clear();

        std::ifstream f(FILE_PATH);

        if (!f.is_open())
            return;

        std::string line;

        // Skip the header row
        std::getline(f, line);

        while (std::getline(f, line)) {
            if (line.empty()) continue;
            ScoreEntry e;

            std::size_t p1 = line.find(',');
            std::size_t p2 = line.find(',', p1 + 1);
            std::size_t p3 = line.find(',', p2 + 1);

            if (p1 == std::string::npos || p2 == std::string::npos || p3 == std::string::npos)
                continue;

            e.name       = line.substr(0, p1);
            e.score      = std::stoi(line.substr(p1 + 1, p2 - p1 - 1));
            e.moves      = std::stoi(line.substr(p2 + 1, p3 - p2 - 1));
            e.difficulty = line.substr(p3 + 1);

            entries.push_back(e);
        }
        f.close();
    }
};
