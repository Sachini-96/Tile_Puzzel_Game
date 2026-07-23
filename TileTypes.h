#pragma once
#include "Tile.h"
#include <string>


//  EmptyTile — safe, no points

class EmptyTile : public Tile {
public:
    EmptyTile(int r, int c) : Tile(r, c) {}

    std::string getSymbol()       const override { return " "; }
    std::string getHiddenSymbol() const override { return "?"; }
    int         getPoints()       const override { return 0;   }
    bool        isBomb()          const override { return false;}
};


//  RewardTile — gives the player bonus points

class RewardTile : public Tile {
    int points;
    std::string label;
public:
    RewardTile(int r, int c, int pts, const std::string& lbl)
        : Tile(r, c), points(pts), label(lbl) {}

    std::string getSymbol()       const override { return label; }
    std::string getHiddenSymbol() const override { return "?";   }
    int         getPoints()       const override { return points; }
    bool        isBomb()          const override { return false;  }
};


//  ClueTile — shows adjacent bomb count (Minesweeper-style)

class ClueTile : public Tile {
    int adjacentBombs;
public:
    ClueTile(int r, int c, int adj)
        : Tile(r, c), adjacentBombs(adj) {}

    void setAdjacentBombs(int n) { adjacentBombs = n; }
    int  getAdjacentBombs()const { return adjacentBombs; }

    std::string getSymbol()       const override { return std::to_string(adjacentBombs); }
    std::string getHiddenSymbol() const override { return "?"; }
    int         getPoints()       const override { return 5;   }   // small clue bonus
    bool        isBomb()          const override { return false;}
};

//  BombTile — ends the game if revealed

class BombTile : public Tile {
public:
    BombTile(int r, int c) : Tile(r, c) {}

    std::string getSymbol()       const override { return "*"; }
    std::string getHiddenSymbol() const override { return "?"; }
    int         getPoints()       const override { return -10; }
    bool        isBomb()          const override { return true; }
};
