#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//place player v player here
void player_vs_player(void)
{
    printf("PvP goes here\n");
}
//player vs ai goes here 
void Player_vs_Ai(void)
{
    printf("PvAi goes here\n");
}
//tournament mode here
void play_tournament(void)
{
    int rounds;

    printf("\n>>> TOURNAMENT MODE <<<\n");

    rounds = read_int_in_range("Enter a number of rounds (1-10): ", 1, 10);
    if(rounds == -1) //back to menu 
        return;
    printf("You chose %d rounds...\n", rounds);

    int score1 = 0; //player 1 win
    int score2 = 0; //player 2 win
    int draws = 0;
 
    
    for(int round=1;round<=rounds;round++)
    {
        int first_player;

        //odd>P1 starts -- even>P2 starts
        if(round %2==1)
            first_player=1;
        else
            first_player=2;

        printf("\n>>> Round %d of %d <<<\n", round, rounds);
        printf("Player %d will start.\n", first_player);

        //made-up results for now
        int winner = rand()%3;

      
        if(winner == 1)
        {
            score1++;
            printf("Player 1 wins round %d!\n", round);
        }
        else if (winner == 2)
        {
            score2++;
            printf("Player 2 wins round %d!\n", round);
        }
        else
        {
            draws++;
            printf("'Tis a draw!!\n");
        } 
    }
        printf("score: Player 1 => %d, Player 2 => %d, Draws => %d\n", score1, score2, draws);

        if(score1>score2)
            printf("Player 1 wins the tournament!\n");
        else if (score2>score1)
            printf("Player 2 wins the tournament!\n");
        else
            printf("The tournament is a tie!\n");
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

