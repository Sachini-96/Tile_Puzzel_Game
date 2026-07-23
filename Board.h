#pragma once
#include "Tile.h"
#include "TileTypes.h"
#include <vector>
#include <memory>
#include <random>
#include <algorithm>
#include <numeric>

//  Board — owns and manages the tile grid

class Board {
    int rows, cols;
    int bombCount;
    int revealedSafe;
    int totalSafe;
    std::vector<std::vector<std::unique_ptr<Tile>>> grid;

public:
    Board(int r, int c, int bombs)
        : rows(r), cols(c), bombCount(bombs), revealedSafe(0)
    {
        generate();
        totalSafe = 0;
        for (int i = 0; i < rows; i++)
            for (int j = 0; j < cols; j++)
                if (!grid[i][j]->isBomb()) totalSafe++;
    }

    void generate() {
        grid.clear();
        grid.resize(rows);
        for (int i = 0; i < rows; i++) {
            grid[i].resize(cols);
            for (int j = 0; j < cols; j++)
                grid[i][j] = std::make_unique<EmptyTile>(i, j);
        }

        std::vector<int> indices(rows * cols);
        std::iota(indices.begin(), indices.end(), 0);
        std::mt19937 rng(std::random_device{}());

        //shuffle board position
        std::shuffle(indices.begin(), indices.end(), rng);

        //place bombs
        int placed = 0;
        for (int idx : indices) {
            if (placed >= bombCount) break;
            int r = idx / cols, c = idx % cols;
            grid[r][c] = std::make_unique<BombTile>(r, c);
            placed++;
        }

        placeRewards(rng);
        buildClues();
    }

    void placeRewards(std::mt19937& rng) {
        struct Reward { int pts; std::string sym; };
        std::vector<Reward> pool = {
            {20,"$"},
            {30,"$"},
            {50,"#"},
            {10,"+"},
            {15,"+"}
        };
        std::shuffle(pool.begin(), pool.end(), rng);
        int placed = 0;
        for (int i = 0; i < rows && placed < (int)pool.size(); i++)
            for (int j = 0; j < cols && placed < (int)pool.size(); j++)
                if (!grid[i][j]->isBomb()) {
                    const auto& rw = pool[placed++];
                    grid[i][j] = std::make_unique<RewardTile>(i, j, rw.pts, rw.sym);
                }
    }

    void buildClues() {
        for (int i = 0; i < rows; i++)
            for (int j = 0; j < cols; j++)
                if (!grid[i][j]->isBomb()) {
                    int adj = countAdjacentBombs(i, j);
                    if (adj > 0)
                        grid[i][j] = std::make_unique<ClueTile>(i, j, adj);
                }
    }

    int countAdjacentBombs(int r, int c) const {
        int count = 0;
        for (int dr = -1; dr <= 1; dr++)
            for (int dc = -1; dc <= 1; dc++) {
                if (dr == 0 && dc == 0) continue;
                int nr = r + dr, nc = c + dc;
                if (inBounds(nr, nc) && grid[nr][nc]->isBomb()) count++;
            }
        return count;
    }

    // Click a tile
    std::string click(int r, int c, int& pointsEarned) {
        if (!inBounds(r, c)) { pointsEarned = 0; return "oob"; }
        Tile* t = grid[r][c].get();
        if (t->isRevealed()) { pointsEarned = 0; return "already"; }

        t->reveal();
        pointsEarned = t->getPoints();

        if (t->isBomb())                      return "bomb";
        revealedSafe++;
        if (dynamic_cast<RewardTile*>(t))     return "reward";
        if (dynamic_cast<ClueTile*>(t))       return "clue";
        return "empty";
    }

    // Give hint

    std::pair<int,int> getHintTile() const {
        std::vector<std::pair<int,int>> candidates;
        for (int i = 0; i < rows; i++)
            for (int j = 0; j < cols; j++) {
                Tile* t = grid[i][j].get();
                if (!t->isRevealed() && !t->isBomb())
                    candidates.push_back({i, j});
            }
        if (candidates.empty()) return {-1, -1};
        // pick a random safe tile
        std::mt19937 rng(std::random_device{}());
        std::uniform_int_distribution<int> dist(0, (int)candidates.size()-1);
        return candidates[dist(rng)];
    }

    // Reveal all tiles (end of game)
    void revealAll() {
        for (int i = 0; i < rows; i++)
            for (int j = 0; j < cols; j++)
                grid[i][j]->reveal();
    }

    bool isWon() const { return revealedSafe >= totalSafe; }

    int   getRows()         const { return rows; }
    int   getCols()         const { return cols; }
    int   getBombCount()    const { return bombCount; }
    int   getTotalSafe()    const { return totalSafe; }
    int   getRevealedSafe() const { return revealedSafe; }
    Tile* getTile(int r, int c) const { return grid[r][c].get(); }

private:
    bool inBounds(int r, int c) const {
        return r >= 0 && r < rows && c >= 0 && c < cols;
    }
};
