#ifndef TILE_H
#define TILE_H

class Tile {
public:
    char color;    // 'B' or 'W'
    int  number;   // 0~11
    bool revealed;

    Tile();
    Tile(char c, int n);
    bool operator<(const Tile& other) const;
};

#endif