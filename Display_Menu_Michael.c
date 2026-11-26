#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Tic_Tac_Toe_Code/Board.c/BoardCodeHeader.h"
#include "Tic_Tac_Toe_Code/Computer/computer.h"
 
int read_int_in_range(const char *prompt, int min, int max);

//place player v player here
void Player_vs_Player(void)
{
    if (BoardSelectio()==1)
        game3x3(0, DIFFICULTY_EASY);
    else
        game4x4(0, DIFFICULTY_EASY);
}
//player vs ai goes here 
void Player_vs_AI(void)
{
    int level = read_int__in_range("Difficulty (1 easy, 2 medium, 3 tough):", 1, 2, 3);
    if (level == -1)
        return;
    if(boardSelection() == 1)
        game3x3(1, (difficulty)level);
    else
        game4x4(1, (difficulty)level);
}
//tournament mode here
void play_tournament(void)
{
    int read_int_in_range(const char *prompt, int min, int max);
    int rounds;
    printf("\n>>> TOURNAMENT MODE <<<\n");

    rounds = read_int_in_range("How many rounds? (1-10): ", 1, 10);
    if (rounds == -1)              //back to menu
        return;

    board = BoardSelection();

    printf("You will play %d rounds...\n", rounds);

    for(int round=1;round<=rounds;round++)
    {
        if (board == 1)
         game3x3(0, DIFFICULTY_EASY);
     else
         game4x4(0, DIFFICULTY_EASY);
        
        int first_player;

        //odd=P1 starts >> even=P2 starts
        if(round %2==1)
            first_player=1;
        else
            first_player=2;

        printf("\n>>> Round %d of %d <<<\n", round, rounds);
        printf("Player %d goes first.\n", first_player);
    }
}

void display_menu(void)
{
    printf("=========================\n");
    printf("      TIC TAC TOE\n");
    printf("=========================\n");
    printf(" 1. Player vs Player\n");
    printf(" 2. Player vs AI\n");
    printf(" 3. Tournament mode\n");
     printf(" 4. Quit\n");
    printf("=========================\n");
}

//ask until player gives whole number (min to max)
int read_int_in_range(const char *prompt, int min, int max)
{
    char line[99];
    char *end;
    long value;

    while (1)
    {
        printf("%s", prompt);

        //read whole line as text
        if(fgets(line, sizeof(line), stdin)==NULL)
            return -1;

        //convert text to number
        value = strtol(line, &end, 10);

        //no digits found
        if(end == line)
        {
            printf("Please enter a number.\n");
            continue;
        }
        //skip trailing spaces and newline
        while(*end== ' ' || *end== '\t' || *end== '\n')
            end++;

        //anything leftover is extra (2x or 2.5)
        if (*end != '\0')
        {
            printf("Enter a number only.\n");
            continue;
        }
        if (value < min || value > max)
        {
            printf("Please enter a number from %d to %d.\n", min, max);
            continue;
        }
        return (int)value;  //passed every check!!
    }
}

int main(void)
{
    int choice = 0;

    do
    {
        display_menu();
        choice = read_int_in_range("Enter your choice (1-4): ", 1, 4);
        if(choice == -1) 
            choice =4;


    switch(choice){
    
    case 1:
        Player_vs_Player();
        break;
    
    case 2:
        Player_vs_AI();
        break;

    case 3:
        play_tournament();
        break;

     case 4:
        printf("Goodbye!\n");
        break;

    default:
        printf("Invalid choice. Please pick 1, 2, 3, or 4.\n");
        break;
        }

    }while(choice!=4);

return 0;
}


