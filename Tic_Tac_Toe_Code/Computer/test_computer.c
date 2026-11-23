#include <stdio.h>
#include <time.h>
#include "computer.h"

static int passed = 0;
static int failed = 0; 

// Prints PASS or FAIL for one check and keeps count. 
static void check(int condition, const char *description)
{
    if (condition)
    {
        printf("  PASS  %s\n", description);
        passed++;
    }
    else
    {
        printf("  FAIL  %s\n", description);
        failed++;
    }
}

// Test 1: Easy on a 3x3 board stored like Member 1's three[9]. 
static void test_easy_3x3(void)
{
    // X in squares 1 and 5, O in square 3. Empty: 2, 4, 6, 7, 8, 9. 
    char three[9] = {'X', '2', 'O', '4', 'X', '6', '7', '8', '9'};
    int seen[9] = {0};
    int i, move, all_empty = 1, all_seen = 1;

    printf("\nTest 1: Easy, 3x3\n");

    for (i = 0; i < 1000; i++)
    {
        move = computer_move(three, 3, 'O', 'X', DIFFICULTY_EASY);

        if (move < 0 || move > 8 || three[move] == 'X' || three[move] == 'O')
            all_empty = 0;
        else
            seen[move] = 1;
    }

    // Every empty square should come up at least once in 1000 tries. 
    for (i = 0; i < 9; i++)
    {
        if (three[i] != 'X' && three[i] != 'O' && !seen[i])
            all_seen = 0;
    }

    check(all_empty, "1000 moves, every one on an empty square");
    check(all_seen, "every empty square gets picked at some point (random)");

    move = computer_move(three, 3, 'O', 'X', DIFFICULTY_EASY);
    printf("  Example: computer (O) picks square %d\n", move + 1);
}

// Test 2: Easy on a 4x4 board stored like Member 1's four[16][3]. 
static void test_easy_4x4(void)
{
    char four[16][3] = {"X", "2", "3", "O", "5", "X", "7", "8",
                        "9", "10", "O", "12", "13", "14", "15", "X"};
    char cells[16];
    int i, move, all_empty = 1;

    printf("\nTest 2: Easy, 4x4\n");

    // Copy the first character of each square: 'X', 'O' or a digit. 
    for (i = 0; i < 16; i++)
        cells[i] = four[i][0];

    for (i = 0; i < 1000; i++)
    {
        move = computer_move(cells, 4, 'O', 'X', DIFFICULTY_EASY);

        if (move < 0 || move > 15 || cells[move] == 'X' || cells[move] == 'O')
            all_empty = 0;
    }

    check(all_empty, "1000 moves, every one on an empty square");

    move = computer_move(cells, 4, 'O', 'X', DIFFICULTY_EASY);
    printf("  Example: computer (O) picks square %d\n", move + 1);
}

// Test 3: cases where there is no valid move. 
static void test_no_move(void)
{
    char full[9] = {'X', 'O', 'X', 'X', 'O', 'O', 'O', 'X', 'X'};
    char three[9] = {'1', '2', '3', '4', '5', '6', '7', '8', '9'};

    printf("\nTest 3: No valid move\n");

    check(computer_move(full, 3, 'O', 'X', DIFFICULTY_EASY) == -1,
          "full board returns -1");
    check(computer_move(three, 5, 'O', 'X', DIFFICULTY_EASY) == -1,
          "board size 5 returns -1");
    check(computer_move(three, 3, 'X', 'X', DIFFICULTY_EASY) == -1,
          "same symbol for both players returns -1");
    check(computer_move(NULL, 3, 'O', 'X', DIFFICULTY_EASY) == -1,
          "NULL board returns -1");
}

// Test 4: no move once someone has already won (checks every kind of line).
static void test_game_already_won(void)
{
    // 3x3 boards. Index layout:  0 1 2 / 3 4 5 / 6 7 8
    char row3[9]  = {'1', 'O', '3',
                     'X', 'X', 'X',   // X fills the middle row
                     'O', '8', '9'};
    char col3[9]  = {'O', 'X', '3',
                     '4', 'X', 'O',
                     '7', 'X', '9'};  // X fills the middle column
    char diag3[9] = {'X', 'O', '3',
                     '4', 'X', 'O',
                     '7', '8', 'X'};  // X: top-left to bottom-right
    char anti3[9] = {'X', 'X', 'O',
                     '4', 'O', 'X',
                     'O', '8', '9'};  // O: top-right to bottom-left

    // 4x4 boards. '-' is an empty square. Index layout: 0-3 / 4-7 / 8-11 / 12-15
    char row4[16]  = {'-', 'O', '-', '-',
                      'O', '-', '-', '-',
                      '-', '-', 'O', '-',
                      'X', 'X', 'X', 'X'};  // X fills the bottom row
    char col4[16]  = {'X', '-', '-', 'O',
                      '-', 'X', '-', 'O',
                      '-', '-', 'X', 'O',
                      '-', '-', '-', 'O'};  // O fills the right column
    char diag4[16] = {'X', 'O', '-', '-',
                      '-', 'X', 'O', '-',
                      '-', '-', 'X', 'O',
                      '-', '-', '-', 'X'};  // X: top-left to bottom-right
    char anti4[16] = {'O', '-', '-', 'X',
                      '-', 'O', 'X', '-',
                      '-', 'X', 'O', '-',
                      'X', '-', '-', '-'};  // X: top-right to bottom-left
    char three4[16] = {'X', 'X', 'X', '-',
                       'O', 'O', '-', '-',
                       '-', '-', '-', '-',
                       '-', '-', '-', '-'}; // only 3 in a row: NOT a win on 4x4

    printf("\nTest 4: Game already won\n");

    check(computer_move(row3, 3, 'O', 'X', DIFFICULTY_EASY) == -1, "3x3: X has a row, returns -1");
    check(computer_move(col3, 3, 'O', 'X', DIFFICULTY_EASY) == -1, "3x3: X has a column, returns -1");
    check(computer_move(diag3, 3, 'O', 'X', DIFFICULTY_EASY) == -1, "3x3: X has a diagonal, returns -1");
    check(computer_move(anti3, 3, 'O', 'X', DIFFICULTY_EASY) == -1, "3x3: O (computer) has the other diagonal, returns -1");

    check(computer_move(row4, 4, 'O', 'X', DIFFICULTY_EASY) == -1, "4x4: X has a row, returns -1");
    check(computer_move(col4, 4, 'O', 'X', DIFFICULTY_EASY) == -1, "4x4: O (computer) has a column, returns -1");
    check(computer_move(diag4, 4, 'O', 'X', DIFFICULTY_EASY) == -1, "4x4: X has a diagonal, returns -1");
    check(computer_move(anti4, 4, 'O', 'X', DIFFICULTY_EASY) == -1, "4x4: X has the other diagonal, returns -1");
    check(computer_move(three4, 4, 'O', 'X', DIFFICULTY_EASY) != -1, "4x4: 3 in a row is not a win, still returns a move");
}

// Calls Medium 100 times and returns 1 if it picks square 'expected' every time.
// Medium can use rand(), so one lucky call would not prove anything.
static int medium_always_picks(const char cells[], int size, int expected)
{
    int i;

    for (i = 0; i < 100; i++)
    {
        if (computer_move(cells, size, 'O', 'X', DIFFICULTY_MEDIUM) != expected)
            return 0;
    }
    return 1;
}

// Test 5: Medium on 3x3. The computer is O, the human is X.
static void test_medium_3x3(void)
{
    // Index layout:  0 1 2 / 3 4 5 / 6 7 8
    char block_row[9]  = {'X', 'X', '3',
                          '4', 'O', '6',
                          '7', '8', '9'};   // X X _ : O must block square 2
    char block_col[9]  = {'X', '2', '3',
                          'X', 'O', '6',
                          '7', '8', '9'};   // X down the left: O must block square 6
    char block_diag[9] = {'O', '2', 'X',
                          '4', 'X', '6',
                          '7', '8', '9'};   // X on the other diagonal: O must block square 6
    char win_first[9]  = {'O', 'O', '3',
                          'X', 'X', '6',
                          '7', '8', 'X'};   // O can win at 2, X threatens 5: winning comes first
    char quiet[9]      = {'X', '2', '3',
                          '4', '5', '6',
                          '7', '8', '9'};   // no threats: any empty square will do
    int seen[9] = {0};
    int i, move, all_empty = 1, different = 0;

    printf("\nTest 5: Medium, 3x3\n");

    check(medium_always_picks(block_row, 3, 2), "blocks X's row (square 3 on screen)");
    check(medium_always_picks(block_col, 3, 6), "blocks X's column (square 7 on screen)");
    check(medium_always_picks(block_diag, 3, 6), "blocks X's diagonal (square 7 on screen)");
    check(medium_always_picks(win_first, 3, 2), "takes its own win instead of blocking");

    // With nothing to win or block, Medium should play like Easy.
    for (i = 0; i < 1000; i++)
    {
        move = computer_move(quiet, 3, 'O', 'X', DIFFICULTY_MEDIUM);
        if (move < 0 || move > 8 || quiet[move] == 'X' || quiet[move] == 'O')
            all_empty = 0;
        else
            seen[move] = 1;
    }
    for (i = 0; i < 9; i++)
        different += seen[i];

    check(all_empty, "no threats: 1000 moves, every one on an empty square");
    check(different > 1, "no threats: picks different squares (random, like Easy)");
}

// Test 6: Medium on 4x4. A threat here means 3 in a line with the 4th square empty.
static void test_medium_4x4(void)
{
    // '-' is an empty square. Index layout: 0-3 / 4-7 / 8-11 / 12-15
    char block_row[16] = {'O', '-', '-', '-',
                          '-', 'O', '-', '-',
                          '-', '-', '-', '-',
                          'X', 'X', 'X', '-'};  // X X X _ : O must block square 15
    char block_col[16] = {'O', '-', '-', 'X',
                          '-', 'O', '-', 'X',
                          '-', '-', '-', 'X',
                          '-', '-', '-', '-'};  // X down the right: O must block square 15
    char win_first[16] = {'-', '-', 'X', '-',
                          'O', 'O', 'O', '-',
                          '-', '-', '-', '-',
                          'X', 'X', 'X', '-'};  // O can win at 7, X threatens 15: winning comes first

    printf("\nTest 6: Medium, 4x4\n");

    check(medium_always_picks(block_row, 4, 15), "blocks X's row (square 16 on screen)");
    check(medium_always_picks(block_col, 4, 15), "blocks X's column (square 16 on screen)");
    check(medium_always_picks(win_first, 4, 7), "takes its own win instead of blocking");
}

static int tough_always_picks(const char cells[], int size, int expected)
{
    int i;

    for (i = 0; i < 100; i++)
    {
        if (computer_move(cells, size, 'O', 'X', DIFFICULTY_TOUGH) != expected)
            return 0;
    }
    return 1;

}
// Test 7: Tough on 3x3. The computer is O, the human is X.
static void test_tough_3x3(void)
{
    // Index layout:  0 1 2 / 3 4 5 / 6 7 8
    char block_row[9]  = {'X', 'X', '3',
                          '4', 'O', '6',
                          '7', '8', '9'};   // X X _ : O must block square 2
    char block_col[9]  = {'X', '2', '3',
                          'X', 'O', '6',
                          '7', '8', '9'};   // X down the left: O must block square 6
    char block_diag[9] = {'O', '2', 'X',
                          '4', 'X', '6',
                          '7', '8', '9'};   // X on the other diagonal: O must block square 6
    char win_first[9]  = {'O', 'O', '3',
                          'X', 'X', '6',
                          '7', '8', 'X'};   // O can win at 2, X threatens 5: winning comes first
    char quiet[9]      = {'X', '2', '3',
                          '4', '5', '6',
                          '7', '8', '9'};   // X in a corner: only the centre doesn't lose
    char example[9]    = {'X', 'O', 'X',
                          'O', 'O', 'X',
                          '7', 'X', '9'};   // worked example: O must block index 8
    char fork_trap[9]  = {'X', '2', '3',
                          '4', 'O', '6',
                          '7', '8', 'X'};   // X in two corners: a corner loses, an edge draws
    int move; 
    printf("\nTest 7: Tough, 3x3\n");
    check(tough_always_picks(quiet, 3, 4), "X in a corner: takes the centre (square 5), the only move that doesn't lose");
    check(tough_always_picks(example, 3, 8), "worked example: blocks X's column (square 9 on screen)");
    move = computer_move(fork_trap, 3, 'O', 'X', DIFFICULTY_TOUGH);
    check(move == 1 || move == 3 || move == 5 || move == 7, "avoids the fork trap: takes an edge, not a corner");
    check(tough_always_picks(block_row, 3, 2), "blocks X's row (square 3 on screen)");
    check(tough_always_picks(block_col, 3, 6), "blocks X's column (square 7 on screen)");
    check(tough_always_picks(block_diag, 3, 6), "blocks X's diagonal (square 7 on screen)");
    check(tough_always_picks(win_first, 3, 2), "takes its own win instead of blocking");
}

// The 8 winning lines on a 3x3 board: 3 rows, 3 columns, 2 diagonals.
static const int lines3[8][3] = { 
                                    {0, 1, 2}, {3, 4, 5}, {6, 7, 8},
                                    {0, 3, 6}, {1, 4, 7}, {2, 5, 8},
                                    {0, 4, 8}, {2, 4, 6} 
                                };

// Returns 1 if the specified player has a whole line on this 3x3 board, else 0.
static int player_has_won(const char b[], char player)
{
    int i, j, count;

    for (i = 0; i < 8; i++)
    {
        count = 0;
        for (j = 0; j < 3; j++)
        {
            if (b[lines3[i][j]] == player)
                count++;
        }
        if (count == 3)
            return 1;
    }
    return 0;
}

 // Returns 1 if game is over (someone has won or no empty squares), else 0.
static int game_over(const char b[])
{
    int i;

    if (player_has_won(b, 'X') || player_has_won(b, 'O'))
        return 1;

    for (i = 0; i < 9; i++)
    {
        if (b[i] != 'X' && b[i] != 'O')
            return 0; // empty square found
    }
    return 1; // no empty squares, game over
}  

static int games_played = 0;   // how many complete games Test 8 has played
static int human_wins (char board[]) // Plays every possible game from this board: the human (X) tries every empty square,
{
    int i, move,wins = 0;
    char saved_x;
    char saved_o;
    for (i = 0; i < 9; i++)
    {
        if (board[i] == 'X' || board[i] == 'O')
            continue;                      // square already taken: skip it

        // The human tries square i.
        saved_x = board[i];
        board[i] = 'X';                    

        if (game_over(board))
        {
            games_played++;                // the human's move ended the game
            if (player_has_won(board, 'X'))                      
                wins++;
        }
        else
        {
            // Tough answers.
            move = computer_move(board, 3, 'O', 'X', DIFFICULTY_TOUGH);
            saved_o = board[move];
            board[move] = 'O';             

            if (game_over(board))
                games_played++;            // Tough's move ended the game
            else
                wins += human_wins(board);               
            board[move] = saved_o;            
        }

        board[i] = saved_x;                    
    }

    return wins;
}

static void test_tough_never_loses(void)
{
    char board[9] = {'1', '2', '3',
                     '4', '5', '6',
                     '7', '8', '9'};
    int human_wins_count;
    char computer_first[9] = {'1', '2', '3',
                              '4', '5', '6',
                              '7', '8', '9'};
    int move;
    
    printf("\nTest 8: Tough never loses\n");
    games_played = 0;
    human_wins_count = human_wins(board);
    check(human_wins_count == 0, "Tough never loses to any sequence of moves");
    printf("  %d complete games played\n", games_played);
    games_played = 0;
    move = computer_move(computer_first, 3, 'O', 'X', DIFFICULTY_TOUGH);   
    computer_first[move] = 'O';                                   
    human_wins_count = human_wins(computer_first);                          
    check(human_wins_count == 0, "computer first: Tough never loses");             
    printf("  %d complete games played\n", games_played);
}

// Test 9: Tough on 4x4. It only looks TOUGH_DEPTH_4X4 moves ahead,
// so it must still block and win, and answer quickly.
static void test_tough_4x4(void)
{
    // '-' is an empty square. Index layout: 0-3 / 4-7 / 8-11 / 12-15
    char board[16]     = {'1', '2', '3', '4',
                          '5', '6', '7', '8',
                          '9', 'X', 'X', 'X',
                          '-', '-', '-', '-'};  // X X X in the third row: O must block index 8
    char win_first[16] = {'-', '-', 'X', '-',
                          'O', 'O', 'O', '-',
                          '-', '-', '-', '-',
                          'X', 'X', 'X', '-'};  // O can win at 7, X threatens 15: winning comes first
    char empty[16]     = {'-', '-', '-', '-',
                          '-', '-', '-', '-',
                          '-', '-', '-', '-',
                          '-', '-', '-', '-'};  // the computer moves first: the slowest case
    clock_t start_time;
    double elapsed_time;
    int move;

    printf("\nTest 9: Tough, 4x4\n");

    check(computer_move(board, 4, 'O', 'X', DIFFICULTY_TOUGH) == 8, "blocks X's row (square 9 on screen)");
    check(computer_move(win_first, 4, 'O', 'X', DIFFICULTY_TOUGH) == 7, "takes its own win instead of blocking");

    start_time = clock();                                           // start the stopwatch
    move = computer_move(empty, 4, 'O', 'X', DIFFICULTY_TOUGH);
    elapsed_time = (double)(clock() - start_time) / CLOCKS_PER_SEC; // stop it, in seconds
    printf("  empty board: picked square %d in %.2f seconds\n", move + 1, elapsed_time);
    check(move >= 0 && move <= 15 && elapsed_time < 2.0, "empty board: answers in under 2 seconds");
}
int main(void)
{
    printf("Computer Opponent tests - Week 2-3\n");

    test_easy_3x3();
    test_easy_4x4();
    test_no_move();
    test_game_already_won();
    test_medium_3x3();
    test_medium_4x4();
    test_tough_3x3();
    test_tough_never_loses();
    test_tough_4x4();
    printf("\n%d passed, %d failed\n", passed, failed);
    return failed == 0 ? 0 : 1;
}
