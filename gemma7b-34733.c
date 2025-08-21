//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3

int main()
{
    int board[BOARD_SIZE][BOARD_SIZE] = {{0, 0, 0},
                                 {0, 0, 0},
                                 {0, 0, 0}};

    int player = 1;
    int move_count = 0;

    // Seed the random number generator
    srand(time(NULL));

    // Game loop
    while (!board[BOARD_SIZE - 1][BOARD_SIZE - 1] && move_count < 9)
    {
        // Get the move
        int move_row = rand() % BOARD_SIZE;
        int move_col = rand() % BOARD_SIZE;

        // Check if the move is valid
        if (board[move_row][move_col] == 0)
        {
            // Make the move
            board[move_row][move_col] = player;

            // Increment the move count
            move_count++;

            // Switch the player
            player *= -1;
        }
    }

    // Game over
    if (board[BOARD_SIZE - 1][BOARD_SIZE - 1] == 0)
    {
        printf("It's a draw!");
    }
    else
    {
        printf("Winner: Player %d!", board[BOARD_SIZE - 1][BOARD_SIZE - 1] * player);
    }

    return 0;
}