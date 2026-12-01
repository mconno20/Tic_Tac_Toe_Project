#ifndef BOARDFUNCTIONS_H
#define BOARDFUNCTIONS_H
#include "computer.h"

void board3x3(); 
void board4x4();
int BoardSelection();
int invalidEntry3x3(int number, int count);
int winCheck3x3();
int invalidEntry4x4(int number, int count);
int winCheck4x4();
void reset_boards();
void game3x3(int vs_computer, Difficulty level, int first_player);
void game4x4(int vs_computer, Difficulty level, int first_player);

#endif

