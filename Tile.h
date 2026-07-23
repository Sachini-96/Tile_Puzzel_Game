#pragma once
#include <string>

class Tile {
protected:
    bool revealed;
    bool flagged;
    int  row, col;

public:
    Tile(int r, int c)
        : revealed(false), flagged(false), row(r), col(c) {}

    virtual ~Tile() = default;

    // every tile type must implement
    virtual std::string getSymbol()      const = 0;
    virtual std::string getHiddenSymbol()const = 0;
    virtual int         getPoints()      const = 0;
    virtual bool        isBomb()         const = 0;

    // Common behaviour
    void reveal()        { revealed = true; }
    void toggleFlag()    { if (!revealed) flagged = !flagged; }

    bool isRevealed()    const { return revealed; }
    bool isFlagged()     const { return flagged;  }
    int  getRow()        const { return row; }
    int  getCol()        const { return col; }

    // Display helper (what the player sees)
    std::string display() const {
        if (flagged  && !revealed) return "F";
        if (!revealed)             return "?";
        return getSymbol();
    }
};
