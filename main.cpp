#include "Game.h"
#include <iostream>
#include <sstream>
#include <limits>

static void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

static void printHelp() {
    std::cout << "\nCommands:\n"
              << "  r <row> <col>  : reveal tile\n"
              << "  hint           : get a hint (-" << 15 << " pts)\n"
              << "  scores         : show leaderboard\n"
              << "  quit           : exit\n\n";
}

static void printBanner() {
    std::cout << "\n--- T I L E   P U Z Z L E   G A M E ---\n\n";
}

static void printBoard(Game& game, const std::string& playerName,
                       const std::string& diff) {
    clearScreen();
    std::cout << "\nPlayer: " << playerName
              << "   Difficulty: " << diff << "\n"
              << "Bombs: " << game.getBoard()->getBombCount()
              << "   Safe tiles: " << game.getBoard()->getTotalSafe() << "\n";
    printHelp();
    game.printBoard();
}

// Ask for difficulty with validation
static std::string askDifficulty() {
    while (true) {
        std::cout << "Select Difficulty (easy/e, medium/m, hard/h): ";
        std::string input;
        std::cin >> input;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        std::string norm = Game::normalizeDiff(input);
        if (!norm.empty()) return norm;

        std::cout << "  Invalid! Please type easy/e, medium/m, or hard/h.\n";
    }
}

// Ask play again
static bool askPlayAgain() {
    std::string choice;
    while (true) {
        std::cout << "\nDo you want to play again? (yes/y  or  no/n): ";
        std::cin >> choice;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        if (choice == "yes" || choice == "y") return true;
        if (choice == "no"  || choice == "n") return false;
        std::cout << "  Please type yes/y or no/n.\n";
    }
}

// One full game session
static void runGame(const std::string& playerName,
                    const std::string& diff, Game& game) {
    game.start(playerName, diff);
    printBoard(game, playerName, diff);

    while (game.getState() == Game::State::PLAYING) {
        std::cout << "\n> ";
        std::string line;
        if (!std::getline(std::cin, line)) break;

        std::istringstream ss(line);
        std::string cmd;
        ss >> cmd;

        if (cmd == "quit") break;

        if (cmd == "scores") {
            game.getScoreManager().printLeaderboard();
            continue;
        }

        // Hint
        if (cmd == "hint") {
            std::string msg = game.getHint();
            printBoard(game, playerName, diff);
            std::cout << ">> " << msg << "\n";
            continue;
        }

        // Reveal
        if (cmd == "r") {
            int r, c;
            if (!(ss >> r >> c)) {
                std::cout << "  Usage: r <row> <col>\n";
                continue;
            }
            std::string msg = game.clickTile(r, c);
            printBoard(game, playerName, diff);
            std::cout << ">> " << msg << "\n";
        } else {
            std::cout << "  Unknown command.\n";
            printHelp();
        }
    }

    // End screen
    clearScreen();
    game.printBoard();
    if (game.getState() == Game::State::WON)
        std::cout << "\n*** YOU WIN! Final score: "
                  << game.getPlayer()->getScore() << "\n";
    else if (game.getState() == Game::State::LOST)
        std::cout << "\n*** GAME OVER. Final score: "
                  << game.getPlayer()->getScore() << "\n";

    game.getScoreManager().printLeaderboard();
}

// Main
int main() {
    clearScreen();
    printBanner();

    Game game;

    std::string playerName;
    std::cout << "Enter your name: ";
    std::getline(std::cin, playerName);
    if (playerName.empty()) playerName = "Player";

    std::string diff = askDifficulty();

    do {
        try {
            runGame(playerName, diff, game);
        } catch (const std::exception& e) {
            std::cerr << "Error: " << e.what() << "\n";
            return 1;
        }

        if (game.getState() == Game::State::PLAYING) break; // quit command

        if (!askPlayAgain()) break;

        // Ask difficulty again for the new game
        std::cout << "\n";
        diff = askDifficulty();
    } while (true);

    clearScreen();
    printBanner();
    std::cout << "Thanks for playing, " << playerName << "! Goodbye!\n";
    game.getScoreManager().printLeaderboard();
    return 0;
}
