//Gemma-7B DATASET v1.0 Category: Percolation Simulator ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_Players 4
#define BOARD_SIZE 5

int main()
{
    // Initialize the game board
    int board[BOARD_SIZE][BOARD_SIZE] = {0};

    // Initialize the players
    int players[MAX_Players] = {0};

    // Seed the random number generator
    srand(time(NULL));

    // Each player takes turns pouring water
    for (int i = 0; i < MAX_Players; i++)
    {
        players[i] = rand() % BOARD_SIZE;
        board[players[i]][players[i]] = 1;
    }

    // Check if the game is over
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        for (int j = 0; j < BOARD_SIZE; j++)
        {
            if (board[i][j] == 0)
            {
                printf("Game over!\n");
                return 0;
            }
        }
    }

    // Print the game board
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        for (int j = 0; j < BOARD_SIZE; j++)
        {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    // Congratulations to the winner
    printf("Congratulations to the winner!\n");

    return 0;
}