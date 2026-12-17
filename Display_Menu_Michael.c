//C00321028 - Michael Connolly

#include <stdio.h>
#include <stdlib.h>
#include "BoardCodeHeader.h"
#include "computer.h"
 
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

//place player v player here
void Player_vs_Player(void)
{
    if (BoardSelection()==1)
        game3x3(0, DIFFICULTY_EASY, 1);
    else
        game4x4(0, DIFFICULTY_EASY,1);
}
//player vs ai goes here 
void Player_vs_AI(void)
{
    int level = read_int_in_range("Difficulty (1 easy, 2 medium, 3 tough):", 1, 3);
    if (level == -1)
        return;
    if(BoardSelection() == 1)
        game3x3(1, (Difficulty)level,1);
    else
        game4x4(1, (Difficulty)level,1);
}
//tournament mode here
void play_tournament(void)
{
    int rounds;
    int board;
 
    printf("\n>>> TOURNAMENT MODE <<<\n");

    rounds = read_int_in_range("How many rounds? (1-10): ", 1, 10);
    if (rounds == -1)              //leave tournament mode
        return;

    board = BoardSelection();


    for(int round=1;round<=rounds;round++)
     {
       int first_player;

                       //odd=P1 starts >> even=P2 starts
        if(round %2==1)
            first_player=1;
        else
            first_player=2;

      printf("\n>>> Round %d of %d <<<\n", round, rounds);
      printf("Player %d goes first.\n", first_player);
    

      if (board == 1)
       game3x3(0, DIFFICULTY_EASY, first_player);
      else
       game4x4(0, DIFFICULTY_EASY, first_player);
     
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


