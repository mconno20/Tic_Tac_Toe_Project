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
    printf("Tournament mode goes here\n");
}

void display_menu(void)
{
    printf("=========================\n");
    printf("      TIC TAC TOE\n");
    printf("=========================\n");
    printf(" 1. Play on 3x3 board\n");
    printf(" 2. Play on 4x4 board\n");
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


    switch(choice)
    {
    case 1:
        int board_size = read_int_in_range(
        "\nChoose board size:\n"
        "1.3x3\n"
        "2.4x4\n"
        "Enter choice: ",
        1, 2);

        if(board_size == 1)
            play_board_a();
        else
            play_board_b();
        break;
    }
    case 2:
        {
        int board_size = read_int_in_range(
        "\nChoose board size:\n"
        "1.3x3\n"
        "2.4x4\n"
        "Enter choice: ",
        1, 2);

        if(board_size == 1)
            play_board_a();
        else
            play_board_b();
        }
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

