#ifndef COMPUTER_H
#define COMPUTER_H
#define COMPUTER_MIN_SIZE 3 
#define COMPUTER_MAX_SIZE 4
// Difficulty levels. The values match a 1/2/3 menu choice. 
typedef enum
{
    DIFFICULTY_EASY = 1,
    DIFFICULTY_MEDIUM = 2,
    DIFFICULTY_TOUGH = 3
} Difficulty;


// Chooses the computer's next move.
//   cells    - the board's squares, row by row (size * size chars). Only read, never changed.
//              Any square that isn't the computer's or human's symbol counts as empty.
//   size     - 3 for a 3x3 board, 4 for a 4x4 board.
//   computer - the computer's symbol, e.g. 'O'.
//   human    - the human's symbol, e.g. 'X'.
//   level    - DIFFICULTY_EASY, DIFFICULTY_MEDIUM or DIFFICULTY_TOUGH.
// Returns the index of the chosen square (0 to size*size - 1; square on screen = index + 1),
// or -1 if there is no empty square, someone has already won, or an input is invalid.
int computer_move(const char cells[], int size, char computer, char human, Difficulty level);

#endif 
