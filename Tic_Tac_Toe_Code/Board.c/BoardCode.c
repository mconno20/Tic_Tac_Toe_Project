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
        char x = 'X', o = 'O';

        do{
            board3x3();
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
            
            if(invalidEntry3x3(number, count) == -1) {
                continue; // skip the rest of the loop and ask for input again
            }

        }while(i == 0);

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

            
        }while(i == 0);
        

    }








    
}



