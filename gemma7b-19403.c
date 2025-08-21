//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 20
#define NUM_GENERATIONS 20

int main()
{
    // Seed the random number generator
    srand(time(NULL));

    // Create the game board
    int board[BOARD_SIZE][BOARD_SIZE] = {{0}};

    // Initialize the game board with random values
    for (int r = 0; r < BOARD_SIZE; r++)
    {
        for (int c = 0; c < BOARD_SIZE; c++)
        {
            board[r][c] = rand() % 2;
        }
    }

    // Simulate the game of life for NUM_GENERATIONS generations
    for (int g = 0; g < NUM_GENERATIONS; g++)
    {
        // Calculate the number of neighbors for each cell
        for (int r = 0; r < BOARD_SIZE; r++)
        {
            for (int c = 0; c < BOARD_SIZE; c++)
            {
                int neighbors = 0;
                for (int dr = -1; dr <= 1; dr++)
                {
                    for (int dc = -1; dc <= 1; dc++)
                    {
                        if (board[r + dr][c + dc] && board[r + dr][c + dc] != 0)
                        {
                            neighbors++;
                        }
                    }
                }

                // Update the cell's state based on its number of neighbors
                if (board[r][c] == 0 && neighbors == 3)
                {
                    board[r][c] = 1;
                }
                else if (board[r][c] == 1 && (neighbors < 2 || neighbors > 3))
                {
                    board[r][c] = 0;
                }
            }
        }
    }

    // Print the final game board
    for (int r = 0; r < BOARD_SIZE; r++)
    {
        for (int c = 0; c < BOARD_SIZE; c++)
        {
            printf("%d ", board[r][c]);
        }
        printf("\n");
    }

    return 0;
}