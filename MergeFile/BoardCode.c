#include <stdio.h>
#include "BoardCodeHeader.h"
#include <stdlib.h>
#include <string.h>

//create a 3x3 and 4x4 board array for tic tac toe
char three[9] = {'1', '2', '3', '4', '5', '6', '7', '8', '9'};
char four[16][3] = {"1", "2", "3", "4", "5", "6", "7", "8", "9", "10", "11", "12", "13", "14", "15", "16"};

//3x3 board function
void board3x3() 
{
    printf("\n\n3x3 Tic Tac Toe\n\n");
    printf("Player 1 (X)  -  Player 2 (O)\n\n\n");
    printf("     |     |     \n");
    printf("  %c  |  %c  |  %c\n", three[0], three[1], three[2]);
    printf("_____|_____|_____\n");
    printf("     |     |     \n");
    printf("  %c  |  %c  |  %c\n", three[3], three[4], three[5]);
    printf("_____|_____|_____\n");
    printf("     |     |     \n");
    printf("  %c  |  %c  |  %c\n", three[6], three[7], three[8]);
    printf("     |     |     \n\n");
}

//4x4 board function, array of strings is used to store the values of the board
void board4x4() 
{
    printf("\n\n4x4 Tic Tac Toe\n\n");
    printf("Player 1 (X)  -  Player 2 (O)\n\n\n");
    printf("     |     |     |     \n");
    printf("  %s  |  %s  |  %s  |  %s   \n", four[0], four[1], four[2], four[3]);
    printf("_____|_____|_____|_____\n");
    printf("     |     |     |     \n");
    printf("  %s  |  %s  |  %s  |  %s\n", four[4], four[5], four[6], four[7]);
    printf("_____|_____|_____|_____\n");
    printf("     |     |     |     \n");
    printf("  %s  |  %s |  %s |  %s\n", four[8], four[9], four[10], four[11]);
    printf("_____|_____|_____|_____\n");
    printf("     |     |     |     \n");
    printf("  %s |  %s |  %s |  %s\n", four[12], four[13], four[14], four[15]);
    printf("     |     |     |     \n\n");
}

//board selection function
int BoardSelection() {
    int x = 0;
    int choice = 0;
    while(choice != 1 && choice != 2) {
        printf("Select board size:\n");
        printf("1. 3x3\n");
        printf("2. 4x4\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // consume the newline character left in the input buffer
        if(choice == 1) {
            return 1;
        } 
        else if(choice == 2) {
            return 2;
        } 
        else {
            printf("\nInvalid choice. Please select 1 or 2.\n");
        }
    }
    return choice;
}

int invalidEntry3x3(int number, int count) {
    if(number < 1 || number > 9) {
        printf("\nInvalid box number. Please enter a number between 1 and 9.\n");
        return -1;
    }
    else if(count > 1) {
        printf("\nInvalid input. Please enter a valid box number.\n");
        return -1;
    }
    return 0;
}

int winCheck3x3() {
    if (three[0] == three[1] && three[1] == three[2])
        return 1;
    else if (three[3] == three[4] && three[4] == three[5])
        return 1;
    else if (three[6] == three[7] && three[7] == three[8])
        return 1;
    else if (three[0] == three[3] && three[3] == three[6])
        return 1;
    else if (three[1] == three[4] && three[4] == three[7])
        return 1;
    else if (three[2] == three[5] && three[5] == three[8])
        return 1;
    else if (three[0] == three[4] && three[4] == three[8])
        return 1;
    else if (three[2] == three[4] && three[4] == three[6])
        return 1;
    else if (three[0] != '1' && three[1] != '2' && three[2] != '3'
             && three[3] != '4' && three[4] != '5' && three[5] != '6'
             && three[6] != '7' && three[7] != '8' && three[8] != '9')
        return 0;
    else
        return -1;
}

int invalidEntry4x4(int number, int count) {
    if(number < 1 || number > 16) {
        printf("\nInvalid box number. Please enter a number between 1 and 16.\n");
        return -1;
    }
    else if(count > 2) {
        printf("\nInvalid input. Please enter a valid box number.\n");
        return -1;
    }
    return 0;
}

int winCheck4x4(){
    if(four[0][0] == four[1][0] && four[1][0] == four[2][0] && four[2][0] == four[3][0])
        return 1;
    else if(four[4][0] == four[5][0] && four[5][0] == four[6][0] && four[6][0] == four[7][0])
        return 1;
    else if(four[8][0] == four[9][0] && four[9][0] == four[10][0] && four[10][0] == four[11][0])
        return 1;
    else if(four[12][0] == four[13][0] && four[13][0] == four[14][0] && four[14][0] == four[15][0] && four[12][1] == four[13][1] && four[13][1] == four[14][1] && four[14][1] == four[15][1])
        return 1;
    else if(four[0][0] == four[4][0] && four[4][0] == four[8][0] && four[8][0] == four[12][0])
        return 1;
    else if(four[1][0] == four[5][0] && four[5][0] == four[9][0] && four[9][0] == four[13][0])
        return 1;
    else if(four[2][0] == four[6][0] && four[6][0] == four[10][0] && four[10][0] == four[14][0])
        return 1;
    else if(four[3][0] == four[7][0] && four[7][0] == four[11][0] && four[11][0] == four[15][0])
        return 1;
    else if(four[0][0] == four[5][0] && four[5][0] == four[10][0] && four[10][0] == four[15][0])
        return 1;
    else if(four[3][0] == four[6][0] && four[6][0] == four[9][0] && four[9][0] == four[12][0])
        return 1;
    else if(four[0][0] != '1' && four[1][0] != '2' && four[2][0] != '3' && four[3][0] != '4' && four[4][0] != '5'
            && four[5][0] != '6' && four[6][0] != '7' && four[7][0] != '8' && four[8][0] != '9' && four[9][0] != '1'
            && four[10][0] != '1' && four[11][0] != '1' && four[12][0] != '1' && four[13][0] != '1' && four[14][0] != '1'
            && four[15][0] != '1'){
            return 0;    
        }
    else
        return -1;
    
}

void reset_boards(){
    for(int k = 0; k < 9; k++){//sets 3x3 and 4x4 elements from 1-9 back to original box numbers
        three[k] = '1' + k;
        four[k][0] = '1' + k;
    }   
    for(int k = 9; k < 16; k++)//sets 4x4 first index elements from 10-16 back to original box numbers
        four[k][0] = '1';
    for (int i = 0; i < 7; i++)//sets 4x4 second index elements from 10-16 back to original box numbers
        four[i+9][1] = '0' + i;
}

void game3x3(int vs_computer, Difficulty level, int first_player){
    int player = first_player, i = -1;
    reset_boards(); 
        char m;

        do{
            board3x3();
            //this loop requests the box input, it checks the amount of characters entered to prevent turn skipping.
            char ch;
            int number = 0, count = 0;
            if(vs_computer && player == 2){
                number = computer_move(three, 3, 'O', 'X', level) + 1;
                count = 1;
                printf("\nComputer chose box: %d", number);
            }
            else{
                printf("player %d enter a box: ", player);
                while((ch = getchar()) != '\n'){
                    number = number * 10 + (ch - '0'); //converts number character to corresponding integer value
                    count++;
                }

                if(number > 0 && number <= 9)
                    printf("\nYou entered box: %d", number);
                //end of box input loop
                }
            
            
            //checking for invalid inputs
            int result = invalidEntry3x3(number, count);

            if(result == -1){
                continue; // skip the rest of the loop and ask for input again
            }
            //end of invalid input checker
                
            //Game play for selecting X and O inputs
            if(player == 1)
                m = 'X';
            if(player == 2)
                m = 'O';


            //processing player selection 3x3
            if(three[0] == '1' && number == 1)
                three[0] = m;
            else if(three[1] == '2' && number == 2)
                three[1] = m;
            else if(three[2] == '3' && number == 3)
                three[2] = m;
            else if(three[3] == '4' && number == 4)
                three[3] = m;
            else if(three[4] == '5' && number == 5)
                three[4] = m;
            else if(three[5] == '6' && number == 6)
                three[5] = m;
            else if(three[6] == '7' && number == 7)
                three[6] = m;
            else if(three[7] == '8' && number == 8)
                three[7] = m;
            else if(three[8] == '9' && number == 9)
                three[8] = m;
            else{
                printf("\n\nBox already in use");
                continue;
            }

            //win check function call
            i = winCheck3x3();
       
            //is game a draw?
            if(i == 0){
                board3x3();
                printf("\nGame is a draw\n");
                break;
            }

            //who wins?
            else if(i == 1){
                board3x3();
                printf("\n\nPlayer %d wins!!\n", player);
                break;
            }

            //player change
            if(player == 1){
                player = 2;
            }
            else if(player == 2){
                player = 1;
            }
    
        }while(i == -1);

}

void game4x4(int vs_computer, Difficulty level, int first_player){
    int player = first_player, i = -1;
    reset_boards();
        char m;

        do{
            board4x4();
            //this loop requests the box input, it checks the amount of characters entered to prevent turn skipping.
            char ch;
            int number = 0, count = 0;
            if(vs_computer && player == 2){
                char cells[16];
                for(int k = 0; k < 16; k++)
                    cells[k] = four[k][0];
                number = computer_move(cells, 4, 'O', 'X', level) + 1;
                count = 1;
                printf("\nComputer chose box: %d", number);
            }
            else{
                printf("player %d enter a box: ", player);
                while((ch = getchar()) != '\n'){
                    number = number * 10 + (ch - '0'); //converts number character to corresponding integer value
                    count++;
                }

                if(number > 0 && number <= 9)
                    printf("\nYou entered box: %d", number);
                //end of box input loop
                }

            //checking for invalid inputs
            int result = invalidEntry4x4(number, count);

            if(result == -1) {
                continue; // skip the rest of the loop and ask for input again
            }
            //end of invalid input checker

            //setting player 1 or player 2 symbols
            if(player == 1)
                m = 'X';
            if(player == 2)
                m = 'O';


            //processing player selection 4x4, this will be quite long
            if(number == 1 && (four[0][0] == '1')){
                four[0][0] = m;
            }
            else if(number == 2 && (four[1][0] == '2')){
                four[1][0] = m;
            }
            else if(number == 3 && (four[2][0] == '3')){
                four[2][0] = m;
            }
            else if(number == 4 && (four[3][0] == '4')){
                four[3][0] = m;
            }
            else if(number == 5 && (four[4][0] == '5')){
                four[4][0] = m;
            }
            else if(number == 6 && (four[5][0] == '6')){
                four[5][0] = m;
            }
            else if(number == 7 && (four[6][0] == '7')){
                four[6][0] = m;
            }
            else if(number == 8 && (four[7][0] == '8')){
                four[7][0] = m;
            }
            else if(number == 9 && (four[8][0] == '9')){
                four[8][0] = m;
            }
            else if(number == 10 && (four[9][0] == '1' && four[9][1] == '0')){
                four[9][0] = m;
                four[9][1] = ' ';
            }
            else if(number == 11 && (four[10][0] == '1' && four[10][1] == '1')){
                four[10][0] = m;
                four[10][1] = ' ';
            }
            else if(number == 12 && (four[11][0] == '1' && four[11][1] == '2')){
                four[11][0] = m;
                four[11][1] = ' ';
            }
            else if(number == 13 && (four[12][0] == '1' && four[12][1] == '3')){
                four[12][0] = m;
                four[12][1] = ' ';
            }
            else if(number == 14 && (four[13][0] == '1' && four[13][1] == '4')){
                four[13][0] = m;
                four[13][1] = ' ';
            }
            else if(number == 15 && (four[14][0] == '1' && four[14][1] == '5')){
                four[14][0] = m;
                four[14][1] = ' ';
            }
            else if(number == 16 && (four[15][0] == '1' && four[15][1] == '6')){
                four[15][0] = m;
                four[15][1] = ' ';
            }
            else{
                printf("\n\nBox already in use");
                continue;
            }
            //End of Symbol placement for 4x4

            //check for wins or draws
            i = winCheck4x4();

            if(i == 1){
                board4x4();
                printf("\n\nplayer %d Wins!!\n", player);
                break;
            }

            else if(i == 0){
                board4x4();
                printf("\n\nGame is a draw.\n");
            }
            //player change
            if(player == 1){
                player = 2;
            }
            else if(player == 2){
                player = 1;
            }

        }while(i == -1);
}





