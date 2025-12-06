#include "Console.h"
#include <iostream>
#include <locale>
#include <conio.h>
#include <cstdlib>

using namespace std;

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

// 콘솔 초기화
void initConsole() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    std::locale::global(std::locale(""));
    std::wcout.imbue(std::locale());
    std::cout.imbue(std::locale());

    system("mode con:cols=90 lines=30");
}

void cls() {
    system("cls");
}

void gotoXY(int x, int y) {
    setPos((short)x, (short)y);
}

int keyControl() {
    char temp = _getch();

    if (temp == 'w' || temp == 'W') return UP;
    if (temp == 's' || temp == 'S') return DOWN;
    if (temp == 'a' || temp == 'A') return LEFT;
    if (temp == 'd' || temp == 'D') return RIGHT;
    if (temp == ' ')                 return SUBMIT;
    return -1;
}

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

// 메뉴
int drawMenu() {
    int x = 40;
    int y = 21;

    int cur = 0;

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
            return cur;
        default:
            break;
        }
    }
}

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

// 다시 할지 물어보기
bool msgReplay() {
    return msgAsk("                    다시 하시겠습니까? (스페이스: 예, 기타 키: 아니오)");
}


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

bool msgCenterReplay(int width) {
    return msgCenterAsk("다시 하시겠습니까? (스페이스: 예, 기타 키: 아니오)", width);
}

void msgCenterContinue(const std::string& text, int width) {
    msgCenterLine(text, width);
}
