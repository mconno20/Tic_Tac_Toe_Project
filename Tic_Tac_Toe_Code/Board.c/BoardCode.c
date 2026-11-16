#include <stdio.h>
#include <stdlib.h>
#include <string.h>
//create a 3x3 and 4x4 board array for tic tac toe
int three[9] = {1, 2, 3, 4, 5, 6, 7, 8, 9};
int four[16] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16};

//3x3 board function
void board3x3() 
{
    printf("\n\n3x3 Tic Tac Toe\n\n\n");
    printf("Player 1 (X)  -  Player 2 (O)\n\n\n");
    printf("     |     |     \n");
    printf("  %d  |  %d  |  %d\n", three[0], three[1], three[2]);
    printf("_____|_____|_____\n");
    printf("     |     |     \n");
    printf("  %d  |  %d  |  %d\n", three[3], three[4], three[5]);
    printf("_____|_____|_____\n");
    printf("     |     |     \n");
    printf("  %d  |  %d  |  %d\n", three[6], three[7], three[8]);
    printf("     |     |     \n\n");
}

//4x4 board function
void board4x4() 
{
    printf("\n\n4x4 Tic Tac Toe\n\n\n");
    printf("Player 1 (X)  -  Player 2 (O)\n\n\n");
    printf("     |     |     |     \n");
    printf("  %d  |  %d  |  %d  |  %d   \n", four[0], four[1], four[2], four[3]);
    printf("_____|_____|_____|_____\n");
    printf("     |     |     |     \n");
    printf("  %d  |  %d  |  %d  |  %d\n", four[4], four[5], four[6], four[7]);
    printf("_____|_____|_____|_____\n");
    printf("     |     |     |     \n");
    printf("  %d  |  %d | %d  |  %d\n", four[8], four[9], four[10], four[11]);
    printf("_____|_____|_____|_____\n");
    printf("     |     |     |     \n");
    printf("  %d |  %d |  %d |  %d\n", four[12], four[13], four[14], four[15]);
    printf("     |     |     |     \n\n");
}

//board selection function
int x = 0;
void BoardSelection() {
    int choice;
    while(choice != 1 && choice != 2) {
        printf("Select board size:\n");
        printf("1. 3x3\n");
        printf("2. 4x4\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        if(choice == 1) {
            board3x3();
            x = 1;
        } 
        else if(choice == 2) {
            board4x4();
            x = 2;
        } 
        else {
            printf("Invalid choice. Please select 1 or 2.\n");
        }
    }
}

int main() {
    BoardSelection();
    printf("You selected a %dx%d board.\n", x, x);
    return 0;
}



