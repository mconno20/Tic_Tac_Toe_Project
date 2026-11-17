#include <stdio.h>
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

int main(void)
{
    printf("Computer Opponent tests - Week 1\n");

    test_easy_3x3();
    test_easy_4x4();
    test_no_move();

    printf("\n%d passed, %d failed\n", passed, failed);
    return failed == 0 ? 0 : 1;
}
