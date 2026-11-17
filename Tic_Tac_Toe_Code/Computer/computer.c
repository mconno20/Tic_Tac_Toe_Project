
//computer.c - Computer Opponent module 
// Week 1: computer_move() takes the board, the two symbols and the difficulty, and returns a move. 
// Easy mode (random move) works.
// Medium and Tough fall back to Easy until they are written.

#include <stdlib.h> 
#include <time.h>  
#include "computer.h"

// Largest board has 4 x 4 = 16 squares. 
#define MAX_SQUARES (COMPUTER_MAX_SIZE * COMPUTER_MAX_SIZE)

//Calls srand() the first time only, so rand() gives different numbers each time the program runs.
static void seed_random_once(void)
{
    static int seeded = 0; /* keeps its value between calls */

    if (!seeded)
    {
        srand((unsigned int)time(NULL));
        seeded = 1;
    }
}

// Returns 1 if the square holds neither player's symbol, else 0.
static int is_empty(char square, char computer, char human)
{
    return square != computer && square != human;
}

// EASY: pick any empty square at random.
//  1. Make a list of the index of every empty square.
//  2. Pick a random position in that list.
static int easy_move(const char cells[], int size, char computer, char human)
{
    int empty_list[MAX_SQUARES];
    int empty_count = 0;
    int i;

    for (i = 0; i < size * size; i++)
    {
        if (is_empty(cells[i], computer, human))
        {
            empty_list[empty_count] = i;
            empty_count++;
        }
    }

    if (empty_count == 0) /* board is full */
        return -1;

    seed_random_once();
    return empty_list[rand() % empty_count]; /* rand() % n gives 0 to n-1 */
}

int computer_move(const char cells[], int size, char computer, char human,
                  Difficulty level)
{
    /* Reject bad arguments. */
    if (cells == NULL || computer == human)
        return -1;
    if (size < COMPUTER_MIN_SIZE || size > COMPUTER_MAX_SIZE)
        return -1;

    switch (level)
    {
    case DIFFICULTY_EASY:
        return easy_move(cells, size, computer, human);

    case DIFFICULTY_MEDIUM: // TODO Week 2: block the human's winning move 
    case DIFFICULTY_TOUGH:  // TODO Week 2-3: minimax                      
        return easy_move(cells, size, computer, human);

    default:
        return -1;
    }
}
