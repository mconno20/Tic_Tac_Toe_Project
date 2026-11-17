
//computer.c - Computer Opponent module 
// Week 1: computer_move() takes the board, the two symbols and the difficulty, and returns a move. 
// Easy mode (random move) works.
// Week 2, Day 1: has_won() checks for a winner; no move is made once the game is won.
// Week 2, Day 2: Medium mode wins if it can, otherwise blocks the human, otherwise moves at random.
// Tough falls back to Easy until it is written.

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

// Returns 1 if 'player' has filled a whole row, column or diagonal, else 0.
// A win needs the whole line: 3 in a row on 3x3, 4 in a row on 4x4.
// Square (row, col) is at index row * size + col.
static int has_won(const char board[], int size, char player)
{
    int row, col, i, count;

    // Rows: count the player's symbols along each row.
    for (row = 0; row < size; row++)
    {
        count = 0;
        for (col = 0; col < size; col++)
        {
            if (board[row * size + col] == player)
                count++;
        }
        if (count == size)
            return 1;
    }

    // Columns: same idea, going down each column.
    for (col = 0; col < size; col++)
    {
        count = 0;
        for (row = 0; row < size; row++)
        {
            if (board[row * size + col] == player)
                count++;
        }
        if (count == size)
            return 1;
    }

    // Diagonal from top-left to bottom-right: (0,0), (1,1), (2,2)...
    count = 0;
    for (i = 0; i < size; i++)
    {
        if (board[i * size + i] == player)
            count++;
    }
    if (count == size)
        return 1;

    // Diagonal from top-right to bottom-left: (0,size-1), (1,size-2)...
    count = 0;
    for (i = 0; i < size; i++)
    {
        if (board[i * size + (size - 1 - i)] == player)
            count++;
    }
    if (count == size)
        return 1;

    return 0;
}

// Returns the index of an empty square where 'player' would win straight away,
// or -1 if there is no such square.
// How: on a copy of the board, put 'player' in each empty square in turn,
// ask has_won(), then put the square back the way it was.
static int find_winning_move(const char cells[], int size, char computer, char human, char player)
{
    char board[MAX_SQUARES]; // our own copy, because cells[] is read-only
    char saved;
    int i;

    for (i = 0; i < size * size; i++)
        board[i] = cells[i];

    for (i = 0; i < size * size; i++)
    {
        if (is_empty(board[i], computer, human))
        {
            saved = board[i];
            board[i] = player;             // try the move
            if (has_won(board, size, player))
                return i;                  // this square wins for 'player'
            board[i] = saved;              // undo the move
        }
    }

    return -1;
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

// MEDIUM: look one move ahead.
//  1. If the computer can win with this move, take that square.
//  2. Otherwise, if the human could win on their next move, block that square.
//  3. Otherwise, pick a random empty square (same as Easy).
static int medium_move(const char cells[], int size, char computer, char human)
{
    int move;

    move = find_winning_move(cells, size, computer, human, computer); // can I win?
    if (move != -1)
        return move;

    move = find_winning_move(cells, size, computer, human, human);    // can they win?
    if (move != -1)
        return move;                                                  // block them

    return easy_move(cells, size, computer, human);
}

int computer_move(const char cells[], int size, char computer, char human,
                  Difficulty level)
{
    /* Reject bad arguments. */
    if (cells == NULL || computer == human)
        return -1;
    if (size < COMPUTER_MIN_SIZE || size > COMPUTER_MAX_SIZE)
        return -1;

    // Game already over: no move to make.
    if (has_won(cells, size, computer) || has_won(cells, size, human))
        return -1;

    switch (level)
    {
    case DIFFICULTY_EASY:
        return easy_move(cells, size, computer, human);

    case DIFFICULTY_MEDIUM:
        return medium_move(cells, size, computer, human);

    case DIFFICULTY_TOUGH:  // TODO Week 2-3: minimax
        return easy_move(cells, size, computer, human);

    default:
        return -1;
    }
}
