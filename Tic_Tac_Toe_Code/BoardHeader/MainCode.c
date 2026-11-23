#include <stdio.h>
#include <string.h>
#include "BoardFunctions.h"

int main(){
    printf("STARTING GAME ------ PLEASE HOLD\n\n");
    int x = BoardSelection();

    if(x == 1){
        game3x3();
    }
    else if(x == 2){
        game4x4();
    }
    getchar();
    return 0;
}
//gcc main.c Board.c -o tictactoe