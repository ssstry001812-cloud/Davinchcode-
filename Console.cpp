#include "Console.h"
#include <iostream>
#include <locale>
#include <conio.h>
#include <cstdlib>

using namespace std;

// ===== 내부 공용 핸들/좌표 래퍼 =====
HANDLE outHandle() {
    return GetStdHandle(STD_OUTPUT_HANDLE);
}

COORD curPos() {
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(outHandle(), &csbi);
    return csbi.dwCursorPosition;
}

void setPos(short x, short y) {
    COORD p{ x, y };
    SetConsoleCursorPosition(outHandle(), p);
}

// ===== 콘솔 초기화 =====
void initConsole() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    std::locale::global(std::locale(""));
    std::wcout.imbue(std::locale());
    std::cout.imbue(std::locale());

    system("mode con:cols=90 lines=30");
}

// ===== 화면 지우기 =====
void cls() {
    system("cls");
}

// ===== 커서 이동 =====
void gotoXY(int x, int y) {
    setPos((short)x, (short)y);
}

// ===== 키 입력 =====
int keyControl() {
    char temp = _getch();

    if (temp == 'w' || temp == 'W') return UP;
    if (temp == 's' || temp == 'S') return DOWN;
    if (temp == 'a' || temp == 'A') return LEFT;
    if (temp == 'd' || temp == 'D') return RIGHT;
    if (temp == ' ')                 return SUBMIT;
    return -1;
}

// ===== 중앙 정렬 출력 유틸 =====
void printCenter(const std::string& text, int width) {
    int len = (int)text.size();
    int spaces = 0;
    if (width > len) spaces = (width - len) / 2;
    std::string line(spaces, ' ');
    line += text;
    std::cout << line;
}

void printCenterLine(const std::string& text, int width) {
    printCenter(text, width);
    std::cout << "\n";
}

// ===== 타이틀 =====
void drawTitle() {
    cls();

    std::cout << "\n\n\n";

    std::cout << "──────────────────────────────────────────────────────────────────────────────────────\n";
    std::cout << "──────────────────────────────────────────────────────────────────────────────────────";
    std::cout << "\n\n\n\n";

    std::cout << "       _____                 __               __                     __        \n";
    std::cout << "      |     | .---.-..--.--.|__|.-----..----.|  |--..----..-----..--|  |.-----.\n";
    std::cout << "      |  --  ||  _  ||  |  ||  ||     ||  __||     ||  __||  _  ||  _  ||  -__|\n";
    std::cout << "      |_____/ |___._|└_____┘|__||__|__||____||__|__||____||_____||_____||_____|\n";

    std::cout << "\n\n\n\n";

    std::cout << "──────────────────────────────────────────────────────────────────────────────────────\n";
    std::cout << "──────────────────────────────────────────────────────────────────────────────────────";
}

// ===== 메뉴 =====
int drawMenu() {
    int x = 40;
    int y = 21;

    int cur = 0; // 0: 게임시작, 1: 게임정보, 2: 종료

    // 메뉴 텍스트를 중앙보다 약간 왼쪽에 정렬
    // (커서로 선택 화살표를 찍어야 해서 완전 중앙은 아님)
    gotoXY(x - 2, y);
    std::cout << "> 게임시작";
    gotoXY(x, y + 2);
    std::cout << "게임정보";
    gotoXY(x, y + 4);
    std::cout << "  종료  ";

    while (1) {
        int n = keyControl();

        switch (n) {
        case UP:
            if (cur > 0) {
                gotoXY(x - 2, y + cur * 2);
                std::cout << " ";
                cur--;
                gotoXY(x - 2, y + cur * 2);
                std::cout << ">";
            }
            break;
        case DOWN:
            if (cur < 2) {
                gotoXY(x - 2, y + cur * 2);
                std::cout << " ";
                cur++;
                gotoXY(x - 2, y + cur * 2);
                std::cout << ">";
            }
            break;
        case SUBMIT:
            return cur;   // 0,1,2
        default:
            break;
        }
    }
}

// ===== 게임 정보 화면 =====
void drawInfo() {
    cls();

    std::cout << "\n\n";

    std::cout << "──────────────────────────────────────────────────────────────────────────────────────\n";
    std::cout << "──────────────────────────────────────────────────────────────────────────────────────\n";

    std::cout << "1. 타일\n";
    std::cout << " - 색(B, W) + 숫자(0~11)\n";
    std::cout << " - 각 숫자마다 B, W 한 장씩(총 24장)\n\n";

    std::cout << "2. 시작\n";
    std::cout << " - 플레이어 / AI 각각 4장 보유\n";

    std::cout << "3. 내 턴\n";
    std::cout << " - 덱에서 타일 1장 뽑기\n";
    std::cout << " - AI의 숨겨진 타일 하나 선택 후 숫자 추리\n";
    std::cout << " - 맞추면 그 타일 공개, 계속 추리할지 선택\n";
    std::cout << " - 두 번째 추리에서 틀리면 방금 뽑은 내 타일 공개\n\n";

    std::cout << "4. AI 턴\n";
    std::cout << " - 규칙은 같고, 계속 추리 여부는 AI가 랜덤 선택\n";
    std::cout << " - 틀리면 AI가 방금 뽑은 타일 공개\n\n";

    std::cout << "5. 승리 조건\n";
    std::cout << " - 한 쪽 타일이 전부 공개되면 그쪽이 패배\n";
    std::cout << " - 덱이 떨어지면 숨겨진 타일 더 많이 남긴 쪽 승리\n\n";

    std::cout << "──────────────────────────────────────────────────────────────────────────────────────\n";
    std::cout << " 아무 키나 누르면 메인 메뉴로 돌아갑니다\n";
    std::cout << "──────────────────────────────────────────────────────────────────────────────────────\n";
    std::cout << "──────────────────────────────────────────────────────────────────────────────────────";

    while (1) {
        if (keyControl() != -1) break;
    }
}

// ===== 줄/메시지 유틸 (기본) =====

// 현재 줄 전체 지우기
void clearLine() {
    COORD cur = curPos();
    COORD start{ 0, cur.Y };
    setPos(start.X, start.Y);

    std::cout << std::string(CONSOLE_WIDTH, ' ');
    setPos(start.X, start.Y);
}

// 한 줄 메시지 + 스페이스 대기 후 지우기
void msgLine(const std::string& text) {
    COORD start = curPos();
    start.X = 0;
    setPos(start.X, start.Y);
    clearLine();
    setPos(start.X, start.Y);

    std::cout << text;

    while (true) {
        int ch = _getch();
        if (ch == ' ') break;
    }

    clearLine();
    setPos(start.X, start.Y);
}

// “계속하려면 ...” 전용
void msgContinue(const std::string& text) {
    msgLine(text);
}

// 질문: 스페이스=예, 기타=아니오
bool msgAsk(const std::string& text) {
    COORD start = curPos();
    start.X = 0;
    setPos(start.X, start.Y);
    clearLine();
    setPos(start.X, start.Y);

    std::cout << text;

    while (true) {
        int ch = _getch();
        if (ch == ' ') {
            clearLine();
            setPos(start.X, start.Y);
            return true;
        }
        else {
            clearLine();
            setPos(start.X, start.Y);
            return false;
        }
    }
}

// 한 줄 메시지 한 번 보여주고 지우기
void msgOnce(const std::string& text) {
    COORD start = curPos();
    start.X = 0;
    setPos(start.X, start.Y);
    clearLine();
    setPos(start.X, start.Y);

    std::cout << text;

    while (true) {
        int ch = _getch();
        if (ch == ' ') break;
    }

    clearLine();
    setPos(start.X, start.Y);
}

// 다시 할지 물어보기 (기본)
bool msgReplay() {
    return msgAsk("                    다시 하시겠습니까? (스페이스: 예, 기타 키: 아니오)");
}

// ===== 중앙 정렬 메시지 유틸 =====

// 중앙 정렬 1회 출력
void msgCenterOnce(const std::string& text, int width) {
    int len = (int)text.size();
    int spaces = 0;
    if (width > len) spaces = (width - len) / 2;

    std::string line(spaces, ' ');
    line += text;

    msgOnce(line);
}

// 중앙 정렬 한 줄 + 스페이스 대기 후 지우기
void msgCenterLine(const std::string& text, int width) {
    int len = (int)text.size();
    int spaces = 0;
    if (width > len) spaces = (width - len) / 2;

    std::string line(spaces, ' ');
    line += text;

    msgLine(line);
}

// 중앙 정렬 질문: 스페이스=예, 기타=아니오
bool msgCenterAsk(const std::string& text, int width) {
    int len = (int)text.size();
    int spaces = 0;
    if (width > len) spaces = (width - len) / 2;

    std::string line(spaces, ' ');
    line += text;

    return msgAsk(line);
}

// 중앙 정렬 다시하기 질문
bool msgCenterReplay(int width) {
    return msgCenterAsk("다시 하시겠습니까? (스페이스: 예, 기타 키: 아니오)", width);
}

// 중앙 정렬 "계속하려면..." 메시지
void msgCenterContinue(const std::string& text, int width) {
    msgCenterLine(text, width);
}
/*
void Game::displayBoard() {
    int playDraw(); {
        int x = 36;
        int y = 8;

        int X = 19;
        int Y = 26;

        const int minX = 19;  // 왼쪽 최대 경계 (첫 숫자 위치)
        const int maxX = 68; // 오른쪽 최대 경계 (11번째 숫자 위치)

        system("cls");

        std::cout << "                    ___            _            _                _      \n";
        std::cout << "                   | . | ___  _ _ <_>._ _  ___ | |_  ___  ___  _| | ___ \n";
        std::cout << "                   | | |<_> || | || || ' |/ | '| . |/ | '/ . |/ . |/ ._>\n";
        std::cout << "                   |___/<___||__/ |_||_|_||_|_.|_|_||_|_.|___/|___||___.\n";

        std::cout << "   ───────────────────────────────────────────────────────────────────────────────────────\n";

        std::cout << "   ┌─────────────────┐\n";
        std::cout << "   │      Score      │\n";
        std::cout << "   ├─────────────────┤         AI";

        gotoxy(x, y - 1);
        displayTiles(computerTiles, false);
        std::cout << "\n";

        std::cout << "   │AI:              │              \n";

        gotoxy(x, y);
        std::cout << "▲ \n";

        std::cout << "   │Player:          │  \n";
        std::cout << "   └─────────────────┘\n";

        std::cout << "\n \n \n \n \n \n";

        std::cout << "                           Player";

        gotoxy(x, y + 9);
        displayTiles(playerTiles, true);
        std::cout << "\n";

        std::cout << "\n";


        std::cout << "   ───────────────────────────────────────────────────────────────────────────────────────\n";
        std::cout << "   ───────────────────────────────────────────────────────────────────────────────────────\n";



        std::cout << "\n \n ";

        while (1) {
            int n = keyControl();

            switch (n) {

            case LEFT: {
                if (x > 36) {
                    gotoxy(x, y);
                    std::cout << " ";

                    gotoxy(x -= 3, y);
                    std::cout << "▲";
                }
                break;
            }
            case RIGHT: {
                if (x < 72) {
                    gotoxy(x, y);
                    std::cout << " ";

                    gotoxy(x += 3, y);
                    std::cout << "▲";
                }
                break;
            }
            case SUBMIT: {
                gotoxy(X, Y - 1);
                std::cout << "0   1   2   3   4   5   6   7   8   9   10  11  - \n";

                while (1) {
                    int n = keyControl();

                    switch (n) {

                    case LEFT: {
                        if (X > 19) {
                            gotoxy(X, Y);
                            std::cout << " ";

                            gotoxy(X -= 4, Y);
                            std::cout << "▲";
                        }
                        break;
                    }
                    case RIGHT: {
                        if (X < 64) {
                            gotoxy(X, Y);
                            std::cout << " ";

                            gotoxy(X += 4, Y);
                            std::cout << "▲";
                        }
                        break;
                    }
                    case SUBMIT: {

                    }
                    }
                }
            }
            }

        }
    }
}


Game::Game() {
    srand(time(0));
    playerHasDrawn = false;
    computerHasDrawn = false;
    initDeck();
    dealInitialTiles();
}

void Game::initDeck() {
    for (int i = 0; i <= 11; i++) {
        deck.push_back(Tile('□', i));
    }
    for (int i = 0; i <= 11; i++) {
        deck.push_back(Tile('■', i));
    }

    random_shuffle(deck.begin(), deck.end());
}

void Game::dealInitialTiles() {
    for (int i = 0; i < 4; i++) {
        playerTiles.push_back(deck.back());
        deck.pop_back();
    }

    for (int i = 0; i < 4; i++) {
        computerTiles.push_back(deck.back());
        deck.pop_back();
    }

    sort(playerTiles.begin(), playerTiles.end());
    sort(computerTiles.begin(), computerTiles.end());
}

void Game::displayTiles(const vector<Tile>& tiles, bool showAll) {
    int size = tiles.size();

    int x = 36;
    int y = 8;



    // 색깔 줄

    for (int i = 0; i < size; i++) {
        cout << tiles[i].color << "   ";
    }
    cout << "\n";



    // 숫자 줄

    cout << "                                   ";
    for (int i = 0; i < size; i++) {

        if (tiles[i].revealed || showAll) {
            if (tiles[i].number < 10) {
                cout << " " << tiles[i].number << " ";
            }
            else {
                cout << tiles[i].number << " ";
            }
        }
        else {
            cout << "  ";
        }

    }
    cout << "\n";


}


bool Game::isGameOver() {  // 게임이 끝났는지(종료 조건 충족) 확인하는 함수
    bool playerAllRevealed = true; // 플레이어의 타일이 전부 공개
    for (const auto& tile : playerTiles) {
        if (!tile.revealed) {
            playerAllRevealed = false;
            break;
        }
    }

    bool computerAllRevealed = true; // AI의 타일이 전부 공개
    for (const auto& tile : computerTiles) {
        if (!tile.revealed) {
            computerAllRevealed = false;
            break;
        }
    }

    return playerAllRevealed || computerAllRevealed;
}

int Game::countHiddenTiles(const vector<Tile>& tiles) { // 아직 공개되지 않은 타일 개수를 세는 함수
    int count = 0;
    for (const auto& tile : tiles) {
        if (!tile.revealed) count++;
    }
    return count;
}

void Game::playerTurn() {
    //cout << "\n================ 플레이어 턴 =================\n";

    if (deck.size() > 0) {
        lastDrawnPlayer = deck.back(); // lastDrawnPlayer로 기록.
        deck.pop_back(); // 덱 맨 뒤에서
        playerHasDrawn = true; // 카드 뽑음 표시

        cout << "타일을 뽑았습니다: " << lastDrawnPlayer.color
            << lastDrawnPlayer.number << "\n";

        playerTiles.push_back(lastDrawnPlayer);
        sort(playerTiles.begin(), playerTiles.end());

        cout << "\n플레이어 패:\n";
        displayTiles(playerTiles, true);
    }

    cout << "\n컴퓨터 패:\n";
    displayTiles(computerTiles, false); // 숫자는 안 보이고, 공개된 것만 숫자 보임.

    int choice;
    do {
        cout << "\n맞출 타일 번호 (1~" << computerTiles.size() << "): ";
        cin >> choice;
        choice--;
    } while (choice < 0 || choice >= computerTiles.size() ||
        computerTiles[choice].revealed);

    int guess;
    cout << "숫자 추측 (0~11): ";
    cin >> guess;

    if (computerTiles[choice].number == guess) {
        cout << "\n정답입니다!\n";
        computerTiles[choice].revealed = true;

        if (isGameOver()) return;

        char cont;
        cout << "계속 추리하시겠습니까? (y/n): ";
        cin >> cont;

        if (cont == 'y' || cont == 'Y') {
            cout << "\n컴퓨터 패:\n";
            displayTiles(computerTiles, false);

            do {
                cout << "\n맞출 타일 번호 (1~" << computerTiles.size() << "): ";
                cin >> choice;
                choice--;
            } while (choice < 0 || choice >= computerTiles.size() ||
                computerTiles[choice].revealed);

            cout << "숫자 추측 (0~11): ";
            cin >> guess;

            if (computerTiles[choice].number == guess) {
                cout << "\n✓ 또 정답입니다!\n";
                computerTiles[choice].revealed = true;
            }
            else {
                cout << "\n✗ 틀렸습니다!\n";
                if (playerHasDrawn) {
                    for (auto& tile : playerTiles) {
                        if (tile.color == lastDrawnPlayer.color &&
                            tile.number == lastDrawnPlayer.number &&
                            !tile.revealed) {
                            tile.revealed = true;
                            cout << "방금 뽑은 타일 " << tile.color << tile.number
                                << "을 공개합니다.\n";
                            break;
                        }
                    }
                }
            }
        }
    }
    else {
        cout << "\n✗ 틀렸습니다!\n";
        if (playerHasDrawn) {
            for (auto& tile : playerTiles) {
                if (tile.color == lastDrawnPlayer.color &&
                    tile.number == lastDrawnPlayer.number &&
                    !tile.revealed) {
                    tile.revealed = true;
                    cout << "방금 뽑은 타일 " << tile.color << tile.number
                        << "을 공개합니다.\n";
                    break;
                }
            }
        }
    }

    playerHasDrawn = false;
}

void Game::computerTurn() {
    cout << "\n================= 컴퓨터 턴 ==================\n";

    if (deck.size() > 0) {
        lastDrawnComputer = deck.back();
        deck.pop_back();
        computerHasDrawn = true;

        cout << "컴퓨터가 타일을 뽑았습니다.\n";

        computerTiles.push_back(lastDrawnComputer);
        sort(computerTiles.begin(), computerTiles.end());
    }

    vector<int> hidden;
    for (int i = 0; i < playerTiles.size(); i++) {
        if (!playerTiles[i].revealed) {
            hidden.push_back(i);
        }
    }

    if (hidden.empty()) return;

    int target = hidden[rand() % hidden.size()];
    int guess = rand() % 12;

    cout << "컴퓨터가 타일 [" << (target + 1) << "]을 "
        << playerTiles[target].color << guess << "로 추측합니다.\n";

    if (playerTiles[target].number == guess) {
        cout << "\n✓ 컴퓨터가 맞췄습니다!\n";
        playerTiles[target].revealed = true;

        if (isGameOver()) return;

        if (rand() % 2 == 1) {
            cout << "컴퓨터가 계속 추리합니다.\n";

            hidden.clear();
            for (int i = 0; i < playerTiles.size(); i++) {
                if (!playerTiles[i].revealed) {
                    hidden.push_back(i);
                }
            }

            if (!hidden.empty()) {
                target = hidden[rand() % hidden.size()];
                guess = rand() % 12;

                cout << "컴퓨터가 타일 [" << (target + 1) << "]을 "
                    << playerTiles[target].color << guess << "로 추측합니다.\n";

                if (playerTiles[target].number == guess) {
                    cout << "\n컴퓨터가 또 맞췄습니다!\n";
                    playerTiles[target].revealed = true;
                }
                else {
                    cout << "\n컴퓨터가 틀렸습니다!\n";
                    if (computerHasDrawn) {
                        for (auto& tile : computerTiles) {
                            if (tile.color == lastDrawnComputer.color &&
                                tile.number == lastDrawnComputer.number &&
                                !tile.revealed) {
                                tile.revealed = true;
                                cout << "컴퓨터의 타일 " << tile.color << tile.number
                                    << "을 공개합니다.\n";
                                break;
                            }
                        }
                    }
                }
            }
        }
    }
    else {
        cout << "\n 컴퓨터가 틀렸습니다!\n";
        if (computerHasDrawn) {
            for (auto& tile : computerTiles) {
                if (tile.color == lastDrawnComputer.color &&
                    tile.number == lastDrawnComputer.number &&
                    !tile.revealed) {
                    tile.revealed = true;
                    cout << "컴퓨터의 타일 " << tile.color << tile.number
                        << "을 공개합니다.\n";
                    break;
                }
            }
        }
    }

    computerHasDrawn = false;
}

void Game::showResult() {
    cout << "\n==============================================\n";
    cout << "                 게임 종료!\n";
    cout << "==============================================\n\n";

    cout << "최종 결과:\n\n";
    cout << "플레이어 패:\n";
    displayTiles(playerTiles, true);

    cout << "\n컴퓨터 패:\n";
    displayTiles(computerTiles, true);

    int playerHidden = countHiddenTiles(playerTiles);
    int computerHidden = countHiddenTiles(computerTiles);

    cout << "\n플레이어 남은 타일: " << playerHidden << "개\n";
    cout << "컴퓨터 남은 타일: " << computerHidden << "개\n\n";

    if (playerHidden > computerHidden) {
        cout << " 플레이어 승리!\n";
    }
    else if (computerHidden > playerHidden) {
        cout << " 컴퓨터 승리!\n";
    }
    else {
        cout << " 무승부!\n";
    }
}

void Game::play() {

    bool playerTurn = true; // 플레이어 먼저 시작

    // 덱에 타일이 남아 있는 동안 반복
    while (!isGameOver() && deck.size() > 0) {
        displayBoard(); // 현재 타일 상태 출력

        if (playerTurn) {
            this->playerTurn(); // 플레이어의 턴
        }
        else {
            this->computerTurn(); // 컴퓨터의 턴
        }

        playerTurn = !playerTurn; // 턴 교대

        // 게임이 아직 끝나지 않았다면 Enter 입력 대기
        if (!isGameOver()) {
            cout << "\nEnter를 눌러 계속...";
            cin.ignore();
            cin.get();
        }
    }

    showResult(); // 게임 결과(승자/무승부) 출력
}
*/
/*
void GameDraw()
{
    system("cls");

    cout << "                    ___            _            _                _      \n";
    cout << "                   | . | ___  _ _ <_>._ _  ___ | |_  ___  ___  _| | ___ \n";
    cout << "                   | | |<_> || | || || ' |/ | '| . |/ | '/ . |/ . |/ ._>\n";
    cout << "                   |___/<___||__/ |_||_|_||_|_.|_|_||_|_.|___/|___||___.\n";

    cout << "   ───────────────────────────────────────────────────────────────────────────────────────\n";

    cout << "   ┌─────────────────┐\n";
    cout << "   │      Score      │\n";
    cout << "   ├─────────────────┤         AI   □  ■  ■  □\n";
    cout << "   │AI:              │              ▲														\n";
    cout << "   │Player:          │  \n";
    cout << "   └─────────────────┘\n";

    cout << "\n \n \n \n \n \n";

    cout << "                           Player   □  ■  ■  □\n";
    cout << "                                    1  2  3  4\n";
    cout << "\n \n";

    cout << "   ───────────────────────────────────────────────────────────────────────────────────────\n";
    cout << "   ───────────────────────────────────────────────────────────────────────────────────────\n";

    cout << "\n \n \n \n \n \n ";

    while (1) {
        if (keyControl() != -1) {

        }
    }
}
*/