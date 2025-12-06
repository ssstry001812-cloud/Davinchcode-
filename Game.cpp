#include "Game.h"
#include "Console.h"

#include <iostream>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <string>

using namespace std;

static char getColorSymbol(char color) {
    if (color == 'W') return 'W';
    if (color == 'B') return 'B';
    return '?';
}

// ================== 생성자 ==================
Game::Game()
    : playerHasDrawn(false),
    computerHasDrawn(false) {
    initDeck();
    dealInitialTiles();
}

// ================== 덱 초기화 ==================
void Game::initDeck() {
    deck.clear();
    for (int i = 0; i <= 11; i++) {
        deck.emplace_back('B', i);
        deck.emplace_back('W', i);
    }
    srand(static_cast<unsigned int>(time(nullptr)));
    random_shuffle(deck.begin(), deck.end());
}

// ================== 초기 패 분배 ==================
void Game::dealInitialTiles() {
    for (int i = 0; i < 4; i++) {
        playerTiles.push_back(deck.back());
        deck.pop_back();
        computerTiles.push_back(deck.back());
        deck.pop_back();
    }
    sort(playerTiles.begin(), playerTiles.end());
    sort(computerTiles.begin(), computerTiles.end());
}

// ================== 타일 출력 ==================
void Game::displayTiles(const vector<Tile>& tiles, bool showAll) {
    int n = static_cast<int>(tiles.size());

    // 1줄: 색 (각 타일 폭 3칸)
    for (int i = 0; i < n; ++i) {
        char sym = getColorSymbol(tiles[i].color);
        cout << " " << sym << " ";      // 예: " B "
    }
    cout << "\n";

    // 2줄: 숫자/?
    std::cout << "                            ";
    for (int i = 0; i < n; ++i) {
        const Tile& tile = tiles[i];
        bool visible = (showAll || tile.revealed);

        if (visible) {
            if (tile.number < 10) {
                cout << " " << tile.number << " ";   // " 3 "
            }
            else {
                cout << " " << tile.number ;          // "10 "
            }
        }
        else {
            cout << " ? ";                           // " ? "
        }
    }
    cout << "\n";
}

// ================== 보드 출력 ==================
void Game::displayBoard() {
    int x = 28;
    int y = 8;

    cls();

    std::cout << "\n";
    printCenterLine("다비치 코드");
    printCenterLine("DavinchCode");
    std::cout << "\n";


    std::cout << "──────────────────────────────────────────────────────────────────────────────────────";
    std::cout << "\n\n\n";

    std::cout << "                      AI";

    gotoXY(x, y - 1);
    displayTiles(computerTiles, false);

    std::cout << "\n\n\n\n\n\n\n\n";
    std::cout << "                  Player";

    gotoXY(x, y + 9);
    displayTiles(playerTiles, true);

    std::cout << "\n\n\n";
    std::cout << "──────────────────────────────────────────────────────────────────────────────────────\n";
    std::cout << "──────────────────────────────────────────────────────────────────────────────────────";
    std::cout << "\n";
}

// ================== 게임 종료 여부 ==================
bool Game::isGameOver() {
    bool playerAllRevealed = true;
    for (const auto& tile : playerTiles) {
        if (!tile.revealed) {
            playerAllRevealed = false;
            break;
        }
    }

    bool computerAllRevealed = true;
    for (const auto& tile : computerTiles) {
        if (!tile.revealed) {
            computerAllRevealed = false;
            break;
        }
    }

    return playerAllRevealed || computerAllRevealed;
}

int Game::countHiddenTiles(const vector<Tile>& tiles) {
    int count = 0;
    for (const auto& tile : tiles)
        if (!tile.revealed) count++;
    return count;
}

// ================== 타일 선택 커서 ==================
int Game::selectComputerTileWithCursor() {
    int x = 29;
    int y = 9;

    int cursorX = x;
    int cursorY = y;
    gotoXY(cursorX, cursorY);
    std::cout << "▲";

    int nTiles = static_cast<int>(computerTiles.size());
    int index = 0;
    const int stepX = 3;

    while (true) {
        int n = keyControl();

        switch (n) {
        case LEFT:
            if (index > 0) {
                gotoXY(cursorX, cursorY);
                std::cout << " ";
                cursorX -= stepX;
                index--;
                gotoXY(cursorX, cursorY);
                std::cout << "▲";
            }
            break;
        case RIGHT:
            if (index < nTiles - 1) {
                gotoXY(cursorX, cursorY);
                std::cout << " ";
                cursorX += stepX;
                index++;
                gotoXY(cursorX, cursorY);
                std::cout << "▲";
            }
            break;
        case SUBMIT:
            if (computerTiles[index].revealed) {
                continue; // 이미 공개된 타일은 선택 불가
            }
            gotoXY(cursorX, cursorY);
            std::cout << " ";
            return index;
        default:
            break;
        }
    }
}

int Game::selectNumberWithCursor() {
    int X = 22;
    int Y = 26;

    const int minX = 22;
    const int maxX = 68;

    gotoXY(X, Y - 1);
    std::cout << "0   1   2   3   4   5   6   7   8   9   10  11\n";

    int cursorX = X;
    int cursorY = Y;
    gotoXY(cursorX, cursorY);
    std::cout << "▲";

    int index = 0;

    while (true) {
        int n = keyControl();

        switch (n) {
        case LEFT:
            if (cursorX > minX && index > 0) {
                gotoXY(cursorX, cursorY);
                std::cout << " ";
                cursorX -= 4;
                index--;
                gotoXY(cursorX, cursorY);
                std::cout << "▲";
            }
            break;
        case RIGHT:
            if (cursorX < maxX && index < 11) {
                gotoXY(cursorX, cursorY);
                std::cout << " ";
                cursorX += 4;
                index++;
                gotoXY(cursorX, cursorY);
                std::cout << "▲";
            }
            break;
        case SUBMIT:
            gotoXY(cursorX, cursorY);
            std::cout << " ";
            return index;
        default:
            break;
        }
    }
}

// ================== 플레이어 틀렸을 때: 타일 공개 ==================
void Game::revealLastDrawnTile() {
    COORD line = curPos();
    line.X = 0;
    setPos(line.X, line.Y);

    msgCenterLine("틀렸습니다!");

    setPos(line.X, line.Y);
    if (playerHasDrawn) {
        bool found = false;
        for (auto& tile : playerTiles) {
            if (tile.color == lastDrawnPlayer.color &&
                tile.number == lastDrawnPlayer.number &&
                !tile.revealed) {
                tile.revealed = true;
                char sym = getColorSymbol(tile.color);
                string msg = "방금 뽑은 타일 ";
                msg += sym;
                msg += to_string(tile.number);
                msg += "을 공개합니다.";
                msgCenterLine(msg);
                found = true;
                break;
            }
        }
        if (!found) {
            msgCenterLine("방금 뽑은 타일을 찾을 수 없습니다.");
        }
    }
    else {
        msgCenterLine("공개할 타일이 없습니다.");
    }

    clearLine();
    setPos(line.X, line.Y);
}

// ================== 플레이어 턴 ==================
void Game::playerTurn() {
    // 덱에서 한 장 뽑기
    if (!deck.empty()) {
        lastDrawnPlayer = deck.back();
        deck.pop_back();
        playerHasDrawn = true;

        playerTiles.push_back(lastDrawnPlayer);
        sort(playerTiles.begin(), playerTiles.end());
    }

    displayBoard();

    // 컴퓨터 타일 선택
    int choice = selectComputerTileWithCursor();
    if (choice < 0 || choice >= (int)computerTiles.size()) {
        msgCenterLine("선택 가능한 컴퓨터 타일이 없습니다.");
        playerHasDrawn = false;
        return;
    }

    displayBoard();

    // 숫자 선택
    int guess = selectNumberWithCursor();
    displayBoard();

    COORD msgLinePos = curPos();
    msgLinePos.X = 0;
    setPos(msgLinePos.X, msgLinePos.Y);

    // 첫 번째 추리
    if (computerTiles[choice].number == guess) {
        msgCenterLine("정답입니다!");
        computerTiles[choice].revealed = true;

        if (isGameOver()) {
            playerHasDrawn = false;
            clearLine();
            setPos(msgLinePos.X, msgLinePos.Y);
            return;
        }

        bool cont = msgCenterAsk("계속 추리하시겠습니까? (스페이스: 계속, 기타 키: 그만)");

        if (cont) {
            displayBoard();

            msgLinePos = curPos();
            msgLinePos.X = 0;
            setPos(msgLinePos.X, msgLinePos.Y);

            choice = selectComputerTileWithCursor();
            if (choice < 0 || choice >= (int)computerTiles.size()) {
                msgCenterLine("선택 가능한 컴퓨터 타일이 없습니다.");
                playerHasDrawn = false;
                return;
            }

            displayBoard();

            guess = selectNumberWithCursor();
            displayBoard();

            msgLinePos = curPos();
            msgLinePos.X = 0;
            setPos(msgLinePos.X, msgLinePos.Y);

            if (computerTiles[choice].number == guess) {
                msgCenterLine("또 정답입니다!");
                computerTiles[choice].revealed = true;
            }
            else {
                revealLastDrawnTile();
            }
        }
    }
    else {
        revealLastDrawnTile();
    }

    playerHasDrawn = false;
}

// ================== 컴퓨터 추측 메시지 ==================
void Game::showComputerGuessStep(int targetIndex, char colorSym, int guessNumber) {
    COORD line = curPos();
    line.X = 0;
    setPos(line.X, line.Y);

    string msg = "AI가 타일 [";
    msg += to_string(targetIndex + 1);
    msg += "]을 ";
    msg += colorSym;
    msg += to_string(guessNumber);
    msg += "로 추측합니다.";
    msgCenterLine(msg);

    clearLine();
    setPos(line.X, line.Y);
}

// ================== 컴퓨터 틀렸을 때 처리 ==================
void Game::computerWrongReveal() {
    COORD line = curPos();
    line.X = 0;
    setPos(line.X, line.Y);

    msgCenterLine("AI가 틀렸습니다!");

    setPos(line.X, line.Y);

    if (computerHasDrawn) {
        bool found = false;
        for (auto& tile : computerTiles) {
            if (tile.color == lastDrawnComputer.color &&
                tile.number == lastDrawnComputer.number &&
                !tile.revealed) {
                tile.revealed = true;
                char sym2 = getColorSymbol(tile.color);
                string msg = "AI의 타일 ";
                msg += sym2;
                msg += to_string(tile.number);
                msg += "을 공개합니다.";
                msgCenterLine(msg);
                found = true;
                break;
            }
        }
        if (!found) {
            msgCenterLine("AI의 방금 뽑은 타일을 찾을 수 없습니다.");
        }
    }
    else {
        msgCenterLine("공개할 컴퓨터 타일이 없습니다.");
    }

    clearLine();
    setPos(line.X, line.Y);
}

// ================== 컴퓨터 턴 ==================
void Game::computerTurn() {
    if (!deck.empty()) {
        lastDrawnComputer = deck.back();
        deck.pop_back();
        computerHasDrawn = true;

        computerTiles.push_back(lastDrawnComputer);
        sort(computerTiles.begin(), computerTiles.end());
    }

    vector<int> hidden;
    for (int i = 0; i < (int)playerTiles.size(); i++)
        if (!playerTiles[i].revealed) hidden.push_back(i);

    if (hidden.empty()) return;

    int target = hidden[rand() % hidden.size()];
    int guess = rand() % 12;
    char sym = getColorSymbol(playerTiles[target].color);

    showComputerGuessStep(target, sym, guess);

    if (playerTiles[target].number == guess) {
        COORD line = curPos();
        line.X = 0;
        setPos(line.X, line.Y);

        msgCenterLine("AI가 맞췄습니다!");

        clearLine();
        setPos(line.X, line.Y);

        playerTiles[target].revealed = true;
        if (isGameOver()) return;

        if (rand() % 2 == 1) {
            msgCenterLine("AI가 계속 추리합니다.");
            clearLine();
            setPos(line.X, line.Y);

            hidden.clear();
            for (int i = 0; i < (int)playerTiles.size(); i++)
                if (!playerTiles[i].revealed) hidden.push_back(i);

            if (!hidden.empty()) {
                target = hidden[rand() % hidden.size()];
                guess = rand() % 12;
                sym = getColorSymbol(playerTiles[target].color);

                showComputerGuessStep(target, sym, guess);

                if (playerTiles[target].number == guess) {
                    line = curPos();
                    line.X = 0;
                    setPos(line.X, line.Y);

                    msgCenterLine("AI가 또 맞췄습니다!");

                    clearLine();
                    setPos(line.X, line.Y);

                    playerTiles[target].revealed = true;
                }
                else {
                    computerWrongReveal();
                }
            }
        }
    }
    else {
        computerWrongReveal();
    }

    computerHasDrawn = false;
}

// ================== 결과 화면 ==================
bool Game::showResult() {
    cls();

    std::cout << "\n\n\n";
    printCenterLine("──────────────────────────────────────────────────────────────────────────────────────");
    printCenterLine("──────────────────────────────────────────────────────────────────────────────────────");
    std::cout << "\n\n\n\n\n\n";

    std::cout << "           _______\n";
    std::cout << "          |     __|.---.-..--------..-----. .-----..--.--..-----..----.\n";
    std::cout << "          |    |  ||  _  ||        ||  -__| |  _  ||  |  ||  -__||   _|\n";
    std::cout << "          |_______||___._||__|__|__||_____| |_____|└_____┘|_____||__|  \n";

    std::cout << "\n\n\n\n\n\n";

    printCenterLine("──────────────────────────────────────────────────────────────────────────────────────");
    printCenterLine("──────────────────────────────────────────────────────────────────────────────────────");

    COORD line = curPos();
    line.X = 0;
    setPos(line.X, line.Y);

    int playerHidden = countHiddenTiles(playerTiles);
    int computerHidden = countHiddenTiles(computerTiles);

    std::string resultMsg;
    if (playerHidden > computerHidden) {
        resultMsg = "You win!";
    }
    else if (computerHidden > playerHidden) {
        resultMsg = "You lose...";
    }
    else {
        resultMsg = "It's a tie!";
    }

    msgCenterOnce(resultMsg, CONSOLE_WIDTH);
    setPos(line.X, line.Y);

    bool replay = msgCenterReplay(CONSOLE_WIDTH);
    return replay;
}

// ================== 게임 플레이 루프 ==================
void Game::play() {
    while (true) {
        bool playerTurnFlag = true;

        // 한 판 진행
        while (!isGameOver() && !deck.empty()) {
            displayBoard();

            if (playerTurnFlag) playerTurn();
            else                computerTurn();

            playerTurnFlag = !playerTurnFlag;

            if (!isGameOver()) {
                msgCenterContinue("계속하려면 스페이스바를 누르세요...", CONSOLE_WIDTH);
            }
        }

        bool replay = showResult();
        if (!replay) break;

        // 다시하기: 상태 초기화
        deck.clear();
        playerTiles.clear();
        computerTiles.clear();
        playerHasDrawn = false;
        computerHasDrawn = false;

        initDeck();
        dealInitialTiles();
    }
}