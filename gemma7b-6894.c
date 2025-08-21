//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 20

int main()
{
    // Create a 2D array to store the game board
    int board[BOARD_SIZE][BOARD_SIZE] = {{0}};

    // Seed the random number generator
    srand(time(NULL));

    // Generate random initial cell states
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        for (int j = 0; j < BOARD_SIZE; j++)
        {
            board[i][j] = rand() % 2;
        }
    }

    // Simulate game of life for 10 generations
    for (int gen = 0; gen < 10; gen++)
    {
        // Calculate the number of neighbors for each cell
        for (int i = 0; i < BOARD_SIZE; i++)
        {
            for (int j = 0; j < BOARD_SIZE; j++)
            {
                int neighbors = 0;
                // Check the four adjacent cells
                if (board[i - 1][j] == 1) neighbors++;
                if (board[i + 1][j] == 1) neighbors++;
                if (board[i][j - 1] == 1) neighbors++;
                if (board[i][j + 1] == 1) neighbors++;

                // Apply the game of life rules
                if (board[i][j] == 0 && neighbors == 3) board[i][j] = 1;
                if (board[i][j] == 1 && (neighbors < 2 || neighbors > 3)) board[i][j] = 0;
            }
        }
    }

    // Print the final game board
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        for (int j = 0; j < BOARD_SIZE; j++)
        {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    return 0;
}