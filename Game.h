#pragma once
#include "Board.h"
#include "Player.h"
#include "ScoreManager.h"
#include <string>
#include <map>
#include <iostream>
#include <stdexcept>


//  ANSI Color codes

namespace Color {
    const std::string RESET   = "\033[0m";
    const std::string BOLD    = "\033[1m";
    const std::string RED     = "\033[31m";
    const std::string YELLOW  = "\033[33m";
    const std::string GREEN   = "\033[32m";
    const std::string BLUE    = "\033[34m";
    const std::string MAGENTA = "\033[35m";
    const std::string WHITE   = "\033[37m";
    const std::string CYAN    = "\033[36m";
}

//  Difficulty level config

struct DifficultyConfig {
    int rows, cols, bombs;
};

//  Game — central controller

class Game {
public:
    enum class State { MENU, PLAYING, WON, LOST };

private:
    std::map<std::string, DifficultyConfig> difficulties;
    std::string currentDifficulty;
    State state;

    std::unique_ptr<Board>  board;
    std::unique_ptr<Player> player;
    ScoreManager            scoreManager;

    int hintsUsed = 0;
    static const int HINT_COST = 15;   // points deducted per hint

public:
    // Board design according to the difficulty level
    Game() : state(State::MENU) {
        difficulties["easy"]   = {4,  4,  3 };
        difficulties["medium"] = {8,  10, 12};
        difficulties["hard"]   = {10, 12, 20};
    }

    // Select difficulty level
    static std::string normalizeDiff(const std::string& input) {
        if (input == "easy"   || input == "e") return "easy";
        if (input == "medium" || input == "m") return "medium";
        if (input == "hard"   || input == "h") return "hard";
        return "";
    }

    // Start / reset
    void start(const std::string& playerName,
               const std::string& diff = "medium") {
        currentDifficulty = diff;
        auto it = difficulties.find(diff);
        if (it == difficulties.end())
            throw std::invalid_argument("Unknown difficulty: " + diff);
        const auto& cfg = it->second;
        board     = std::make_unique<Board>(cfg.rows, cfg.cols, cfg.bombs);
        player    = std::make_unique<Player>(playerName);
        hintsUsed = 0;
        state     = State::PLAYING;
    }

    // Reveal a tile
    std::string clickTile(int r, int c) {
        if (state != State::PLAYING) return "Game not active.";

        int pts = 0;
        std::string result = board->click(r, c, pts);
        player->recordMove(r, c);

        if (result == "already") return "Already revealed!";
        if (result == "oob")     return "Out of bounds!";

        player->addScore(pts);

        if (result == "bomb") {
            player->loseLife();
            if (!player->isAlive()) {
                board->revealAll();
                state = State::LOST;
                return "BOMB! Game over.";
            }
            return "BOMB! Life lost. Lives left: " + std::to_string(player->getLives());
        }

        if (board->isWon()) {
            state = State::WON;
            player->addScore(player->getLives() * 25);
            scoreManager.add({
                player->getName(),
                player->getScore(),
                player->totalMoves(),
                currentDifficulty
            });
            return "WIN! All safe tiles found!";
        }

        if (result == "reward") return "Reward! +" + std::to_string(pts) + " pts";
        if (result == "clue")   return "Clue! +"   + std::to_string(pts) + " pts";
        return "Empty tile.";
    }

    // Hint system
    std::string getHint() {
        if (state != State::PLAYING) return "Game not active.";
        if (player->getScore() < HINT_COST)
            return "Not enough points for a hint! (Need " +
                   std::to_string(HINT_COST) + " pts)";

        auto hint = board->getHintTile();
        int hr = hint.first, hc = hint.second;
        if (hr == -1) return "No safe tiles left to hint!";

        player->addScore(-HINT_COST);
        hintsUsed++;
        return "HINT (-" + std::to_string(HINT_COST) + " pts): "
               "Try tile (" + std::to_string(hr) + ", "
               + std::to_string(hc) + ") -- it is safe!";
    }

    // Colored tile display
    std::string coloredDisplay(Tile* t) const {
        if (!t->isRevealed())
            return Color::MAGENTA + "?" + Color::RESET;

        if (t->isBomb())
            return Color::RED + Color::BOLD + "*" + Color::RESET;

        std::string sym = t->getSymbol();
        if (sym == "1" || sym == "2" || sym == "3" ||
            sym == "4" || sym == "5")
            return Color::BLUE + Color::BOLD + sym + Color::RESET;
        if (sym == "$" || sym == "+")
            return Color::GREEN + Color::BOLD + sym + Color::RESET;

        return Color::YELLOW + "." + Color::RESET;
    }

    // Console rendering
    void printBoard() const {
        if (!board) return;

        int cols = board->getCols();
        int rows = board->getRows();

        std::cout << Color::WHITE << "\n      ";
        for (int j = 0; j < cols; j++)
            std::cout << (j < 10 ? " " : "") << j << " ";
        std::cout << Color::RESET << "\n";

        std::cout << Color::WHITE << "    +";
        for (int j = 0; j < cols; j++) std::cout << "---";
        std::cout << "+" << Color::RESET << "\n";

        for (int i = 0; i < rows; i++) {
            std::cout << Color::WHITE << "    |";
            for (int j = 0; j < cols; j++) std::cout << "   ";
            std::cout << "|" << Color::RESET << "\n";

            std::cout << Color::WHITE
                      << (i < 10 ? "  " : " ") << i << " |"
                      << Color::RESET;
            for (int j = 0; j < cols; j++) {
                Tile* t = board->getTile(i, j);
                std::cout << " " << coloredDisplay(t) << " ";
            }
            std::cout << Color::WHITE << "|" << Color::RESET << "\n";
        }

        std::cout << Color::WHITE << "    |";
        for (int j = 0; j < cols; j++) std::cout << "   ";
        std::cout << "|" << Color::RESET << "\n";

        std::cout << Color::WHITE << "    +";
        for (int j = 0; j < cols; j++) std::cout << "---";
        std::cout << "+" << Color::RESET << "\n";

        std::cout << "\n"
                  << Color::GREEN  << "   Score : " << player->getScore()  << Color::RESET
                  << Color::RED    << "   Lives : " << player->getLives()   << Color::RESET
                  << Color::YELLOW << "   Moves : " << player->totalMoves() << Color::RESET
                  << Color::CYAN   << "   Hints used : " << hintsUsed       << Color::RESET
                  << "\n";
    }

    // Accessors
    State         getState()          const { return state; }
    Board*        getBoard()          const { return board.get(); }
    Player*       getPlayer()         const { return player.get(); }
    ScoreManager& getScoreManager()         { return scoreManager; }
    int           getHintsUsed()      const { return hintsUsed; }

    const std::map<std::string, DifficultyConfig>& getDifficulties() const {
        return difficulties;
    }
};
