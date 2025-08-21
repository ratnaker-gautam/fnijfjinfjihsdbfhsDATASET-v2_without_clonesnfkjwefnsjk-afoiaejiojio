//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: calm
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
    int move_num = 0;

    // Seed the random number generator
    srand(time(NULL));

    // Loop until the game is over
    while (!board[BOARD_SIZE - 1][BOARD_SIZE - 1])
    {
        // Get the player's move
        int move_row = rand() % BOARD_SIZE;
        int move_col = rand() % BOARD_SIZE;

        // If the move is valid, make it
        if (board[move_row][move_col] == 0)
        {
            board[move_row][move_col] = player;
            move_num++;
        }
    }

    // Print the board
    for (int r = 0; r < BOARD_SIZE; r++)
    {
        for (int c = 0; c < BOARD_SIZE; c++)
        {
            printf("%d ", board[r][c]);
        }
        printf("\n");
    }

    // Print the winner
    if (board[BOARD_SIZE - 1][BOARD_SIZE - 1] == player)
    {
        printf("Player %d won!", player);
    }
    else
    {
        printf("It's a draw!");
    }

    return 0;
}