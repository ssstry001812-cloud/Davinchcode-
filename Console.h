#ifndef CONSOLE_H
#define CONSOLE_H

#include <string>
#include <windows.h>

// 방향 키 코드
#define UP     0
#define DOWN   1
#define LEFT   2
#define RIGHT  3
#define SUBMIT 4

// 콘솔 전체 폭 (중앙 정렬에 사용)
static const int CONSOLE_WIDTH = 90;

// 콘솔 초기화/기본
void initConsole();
void drawTitle();
int  drawMenu();
void drawInfo();
void cls();                    // 화면 지우기

// 입력
int  keyControl();

// 커서/좌표
void gotoXY(int x, int y);     // 커서 이동 (짧은 이름)
HANDLE outHandle();            // STD_OUTPUT 핸들
COORD  curPos();               // 현재 커서 위치
void   setPos(short x, short y);

// 줄/메시지 유틸 (기본)
void clearLine();                                 // 현재 줄 전체 지우기
void msgLine(const std::string& text);            // 한 줄 메시지 + 스페이스 대기 후 지우기
void msgContinue(const std::string& text);        // "계속하려면..." 용
bool msgAsk(const std::string& text);             // 질문: 스페이스=예, 기타=아니오
void msgOnce(const std::string& text);            // 한 줄 메시지 1번 보여주고 지우기
bool msgReplay();                                 // 다시 할지 물어보기

// 중앙 정렬 유틸
void printCenter(const std::string& text, int width = CONSOLE_WIDTH);
void printCenterLine(const std::string& text, int width = CONSOLE_WIDTH);

// 중앙 정렬 메시지 유틸
void msgCenterOnce(const std::string& text, int width = CONSOLE_WIDTH);
void msgCenterLine(const std::string& text, int width = CONSOLE_WIDTH);
bool msgCenterAsk(const std::string& text, int width = CONSOLE_WIDTH);
bool msgCenterReplay(int width = CONSOLE_WIDTH);
void msgCenterContinue(const std::string& text, int width = CONSOLE_WIDTH);

#endif