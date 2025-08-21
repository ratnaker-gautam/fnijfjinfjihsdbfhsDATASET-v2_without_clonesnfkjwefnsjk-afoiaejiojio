//Gemma-7B DATASET v1.0 Category: Table Game ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 5
#define PLAYER_ONE_SYMBOL 'X'
#define PLAYER_TWO_SYMBOL 'O'

int main()
{
    // Seed the random number generator
    srand(time(NULL));

    // Create the game board
    char board[BOARD_SIZE][BOARD_SIZE] = {{0, 0, 0, 0, 0},
                                 {0, 0, 0, 0, 0},
                                 {0, 0, 0, 0, 0},
                                 {0, 0, 0, 0, 0},
                                 {0, 0, 0, 0, 0}};

    // Initialize the player's move
    int player_one_move = 0;
    int player_two_move = 0;

    // Game loop
    while (!board[2][2] && player_one_move < BOARD_SIZE && player_two_move < BOARD_SIZE)
    {
        // Get the player's move
        int move = rand() % BOARD_SIZE;

        // Check if the move is valid
        if (board[move][move] == 0)
        {
            // Make the move
            board[move][move] = PLAYER_ONE_SYMBOL;

            // Increment the player's move
            player_one_move++;
        }

        // Get the computer's move
        move = rand() % BOARD_SIZE;

        // Check if the move is valid
        if (board[move][move] == 0)
        {
            // Make the move
            board[move][move] = PLAYER_TWO_SYMBOL;

            // Increment the player's move
            player_two_move++;
        }
    }

    // Check if the player won or the game ended in a draw
    if (board[2][2] == PLAYER_ONE_SYMBOL)
    {
        printf("Player one won!");
    }
    else if (board[2][2] == PLAYER_TWO_SYMBOL)
    {
        printf("Player two won!");
    }
    else
    {
        printf("Draw!");
    }

    return 0;
}