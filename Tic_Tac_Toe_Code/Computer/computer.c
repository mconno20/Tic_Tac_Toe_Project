
//computer.c - Computer Opponent module 
// Week 2-3, Tic Tac Toe Project 
// Easy mode (random empty square) works.
// Medium mode (look one move ahead) works.
// Tough mode (look ahead to the end of the game using minimax) works.
// Tough mode on 4x4 boards is limited to a depth of 5 moves, because the number of possible games is too large to search all the way to the end.

#include <stdlib.h> 
#include <time.h>  
#include "computer.h"
// Largest board has 4 x 4 = 16 squares. 
#define MAX_SQUARES (COMPUTER_MAX_SIZE * COMPUTER_MAX_SIZE)
#define TOUGH_DEPTH_4X4 5 // maximum depth of minimax search for 4x4 boards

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
    return empty_list[rand() % empty_count]; // rand() % n gives 0 to n-1 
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
// Scores the board for the computer, assuming both players play perfectly:
// +1 = computer wins, 0 = draw, -1 = human wins.
// computer_turn is 1 if the computer moves next, 0 if the human does.
// depth is how many more moves it may look ahead; at 0 it stops and scores the board 0.
static int minimax(char board[], int size, char computer, char human, int computer_turn,int depth)
{
    int i;
    int score;
    char saved;
    int best;

    if (has_won(board, size, computer))
        return 1; // computer wins
    if (has_won(board, size, human))
        return -1; // human wins
    if (depth == 0)
        return 0; // draw
    best = computer_turn ? -2 : 2;

    // Big O: this loop checks all n = size*size squares, so one call is O(n).
    // But every empty square calls minimax again, so the total work is about O(b^depth)
    // (b = number of empty squares): exponential. That is why depth is limited on 4x4.
    for (i = 0; i < size * size; i++)
    {
        if (is_empty(board[i], computer, human))
        {
            saved = board[i];
            board[i] = computer_turn ? computer : human;

            score = minimax(board, size, computer, human, !computer_turn, depth - 1);   //call minimax recursively, with the other player moving next, and one less depth to look ahead.

            board[i] = saved; // undo the move

            if (computer_turn)  // computer is trying to maximize the score
            {
                if (score > best)
                    best = score;
            }
            else if (score < best)
            {
                best = score;
            }
        }
    }

    return (best == -2 || best == 2) ? 0 : best;
}

// TOUGH: look ahead to the end of the game using minimax.
//1. If the computer can win with this move, take that square.
//2. Otherwise, if the human could win on their next move, block that square.
//3. Otherwise, use minimax to find the best move.
static int tough_move(const char cells[], int size, char computer, char human)
{
    char board[MAX_SQUARES];
    char saved;
    int i;
    int score;
    int depth;
    int best_score = -2;
    int best_move = -1;

    if (size == 3)
        depth = 9; // maximum depth for 3x3 boards
    else if (size == 4)
        depth = TOUGH_DEPTH_4X4; // maximum depth for 4x4 boards
    for (i = 0; i < size * size; i++)
        board[i] = cells[i];

    for (i = 0; i < size * size; i++)
    {
        if (is_empty(board[i], computer, human))
        {
            saved = board[i];
            board[i] = computer;
            score = minimax(board, size, computer, human, 0, depth);
            board[i] = saved;

            if (score > best_score)
            {
                best_score = score;
                best_move = i;
            }
        }
    }

    return best_move;
}

int computer_move(const char cells[], int size, char computer, char human,
                  Difficulty level)
{
    // Reject bad arguments. 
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

    case DIFFICULTY_TOUGH: 
        return tough_move(cells, size, computer, human);

    default:
        return -1;
    }
}
