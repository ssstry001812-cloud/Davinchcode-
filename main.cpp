#include "Console.h"
#include "Game.h"

int main() {
    initConsole();

    while (1) {
        drawTitle();
        int menu = drawMenu();   // 0: 게임시작, 1: 게임정보, 2: 종료

        if (menu == 0) {         // 게임 시작
            Game game;
            game.play();
        }
        else if (menu == 1) {    // 게임 정보
            drawInfo();
        }
        else if (menu == 2) {    // 종료
            return 0;
        }
    }
}