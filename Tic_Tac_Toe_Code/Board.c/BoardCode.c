#include <stdio.h>
#include <stdlib.h>
#include <string.h>
//create a 3x3 and 4x4 board array for tic tac toe
char three[9] = {'1', '2', '3', '4', '5', '6', '7', '8', '9'};
char four[16][3] = {"1", "2", "3", "4", "5", "6", "7", "8", "9", "10", "11", "12", "13", "14", "15", "16"};

//3x3 board function
void board3x3() 
{
    printf("\n\n3x3 Tic Tac Toe\n\n\n");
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
    printf("\n\n4x4 Tic Tac Toe\n\n\n");
    printf("Player 1 (X)  -  Player 2 (O)\n\n\n");
    printf("     |     |     |     \n");
    printf("  %s  |  %s  |  %s  |  %s   \n", four[0], four[1], four[2], four[3]);
    printf("_____|_____|_____|_____\n");
    printf("     |     |     |     \n");
    printf("  %s  |  %s  |  %s  |  %s\n", four[4], four[5], four[6], four[7]);
    printf("_____|_____|_____|_____\n");
    printf("     |     |     |     \n");
    printf("  %s  |  %s | %s  |  %s\n", four[8], four[9], four[10], four[11]);
    printf("_____|_____|_____|_____\n");
    printf("     |     |     |     \n");
    printf("  %s |  %s |  %s |  %s\n", four[12], four[13], four[14], four[15]);
    printf("     |     |     |     \n\n");
}

//board selection function
int BoardSelection() {
    int x = 0;
    int choice;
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
}

int invalidEntry3x3(int number, int count) {
    if(number < 1 || number > 9) {
        printf("\nInvalid box number. Please enter a number between 1 and 9.\n");
        return -1;
    }
    if(count > 1) {
        printf("\nInvalid input. Please enter a valid box number.\n");
        return -1;
    }
    return 0;
}

int winCheck() {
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
    if(count > 2) {
        printf("\nInvalid input. Please enter a valid box number.\n");
        return -1;
    }
    return 0;
}

int main() {
    int x = BoardSelection();

    if(x == 1){
        int player = 1, i = 0; 
        char m;

        do{
            board3x3();
            //this loop requests the box input, it checks the amount of characters entered to prevent turn skipping.
            int ch, number = 0, count = 0;
            printf("player %d Enter a box: ", player);
            while((ch = getchar()) != '\n'){
                number = number * 10 + (ch - '0');
                //printf("number: %d\n", number);
                count++;
            }
            printf("Number of characters entered: %d\n", count);
            printf("You entered box: %d", number);
            //end of box loop
            
            if(invalidEntry3x3(number, count) == -1)
                continue; // skip the rest of the loop and ask for input again
            
            //Game play for selecting X and O inputs
            if(player == 1)
                m = 'X';
            if(player == 2)
                m = 'O';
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
                printf("\n\nInvalid move Bozo, Select a proper square");
                continue;
            }
            i = winCheck();

            if(player == 1){
                player = 2;
            }
            else if(player == 2){
                player = 1;
            }
            printf("\nplayer = %d", player);
            
            //is game a draw?
            if(i == 0){
                printf("\nGame is a draw");
                break;
            }

            //does X win?
            else if(i == 1 && player == 1){
                board3x3();
                printf("\n\nX wins!");
                break;
            }

            //does O win?
            else if(i == 1 && player == 2){
                board3x3();
                printf("\n\nO wins!");
                break;
            }

            printf("\n I is %d", i);
    
        }while(i == -1);

    }
    else if(x == 2){
        int player = 1, i = 0;

        do{
            board4x4();
            //this loop requests the box input, it checks the amount of characters entered to prevent turn skipping.
            int ch, number = 0, count = 0;
            printf("Enter a box: ");
            while((ch = getchar()) != '\n'){
                number = number * 10 + (ch - '0');
                //printf("number: %d\n", number);
                count++;
            }
            printf("Number of characters entered: %d\n", count);
            printf("You entered box: %d", number);
            //end of box loop
            
            if(invalidEntry4x4(number, count) == -1) {
                continue; // skip the rest of the loop and ask for input again
            }


        }while(i == -1);
        
    

    }








    
}



