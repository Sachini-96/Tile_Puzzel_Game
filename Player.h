#pragma once
#include <string>
#include <vector>
#include <utility>

// tracks score, name, move history

class Player {
    std::string name;
    int score;
    int lives;
    std::vector<std::pair<int,int>> moveHistory;  // (row, col) sequence

public:
    explicit Player(const std::string& n, int startLives = 3)
        : name(n), score(0), lives(startLives) {}

    // Accessors
    std::string getName()  const { return name;  }
    int         getScore() const { return score; }
    int         getLives() const { return lives; }

    // Modifiers
    void addScore(int pts)          { score += pts; if (score < 0) score = 0; }
    void loseLife()                 { if (lives > 0) --lives; }
    bool isAlive()           const  { return lives > 0; }
    void recordMove(int r, int c)   { moveHistory.push_back({r, c}); }

    // History
    const std::vector<std::pair<int,int>>& getHistory() const { return moveHistory; }
    int  totalMoves() const { return static_cast<int>(moveHistory.size()); }

    void reset() {
        score = 0;
        lives = 3;
        moveHistory.clear();
    }
};
