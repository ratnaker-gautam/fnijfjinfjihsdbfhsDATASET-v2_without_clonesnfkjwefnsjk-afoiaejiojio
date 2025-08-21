//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3
#define EMPTY_SPOT -1

int main()
{
    int board[BOARD_SIZE][BOARD_SIZE] = {{EMPTY_SPOT, EMPTY_SPOT, EMPTY_SPOT},
                                {EMPTY_SPOT, EMPTY_SPOT, EMPTY_SPOT},
                                {EMPTY_SPOT, EMPTY_SPOT, EMPTY_SPOT}};

    int player = 1;
    int move = 0;

    // Seed the random number generator
    srand(time(NULL));

    // Loop until the game is over
    while (!board[move / BOARD_SIZE][move % BOARD_SIZE] && move < BOARD_SIZE * BOARD_SIZE)
    {
        // Get the move
        move = rand() % (BOARD_SIZE * BOARD_SIZE);

        // If the move is valid, make it
        if (board[move / BOARD_SIZE][move % BOARD_SIZE] == EMPTY_SPOT)
        {
            board[move / BOARD_SIZE][move % BOARD_SIZE] = player;
            player *= -1;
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

    // Print the winner or draw
    if (board[move / BOARD_SIZE][move % BOARD_SIZE] == player)
    {
        printf("Player %d won!", player);
    }
    else
    {
        printf("It's a draw!");
    }

    return 0;
}