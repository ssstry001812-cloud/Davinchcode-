#ifndef GAME_H
#define GAME_H

#include "Tile.h"
#include <vector>

class Game {
private:
    std::vector<Tile> deck;
    std::vector<Tile> playerTiles;
    std::vector<Tile> computerTiles;

    Tile lastDrawnPlayer;
    Tile lastDrawnComputer;
    bool playerHasDrawn;
    bool computerHasDrawn;

    void initDeck();
    void dealInitialTiles();
    void displayTiles(const std::vector<Tile>& tiles, bool showAll);
    void displayBoard();

    bool isGameOver();
    int  countHiddenTiles(const std::vector<Tile>& tiles);

    void revealLastDrawnTile();
    void playerTurn();
    void computerTurn();
    void showComputerGuessStep(int targetIndex, char colorSym, int guessNumber);
    void computerWrongReveal();

    bool showResult();   // 게임 끝 화면 + 다시하기 여부

    int selectComputerTileWithCursor();
    int selectNumberWithCursor();

public:
    Game();
    void play();
};

#endif