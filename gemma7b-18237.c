//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: Ada Lovelace
#include <stdio.h>

void main()
{
    int board[10][10] = {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 1, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 1, 0, 0, 0, 0},
                              {0, 0, 0, 1, 0, 1, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 1, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 1, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 1, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}
                           };

    int generations = 0;

    // Game of Life rules
    while (board[5][5] != 1 && generations < 10)
    {
        // Calculate the number of neighbors for each cell
        for (int r = 0; r < 10; r++)
        {
            for (int c = 0; c < 10; c++)
            {
                int num_neighbors = 0;
                if (board[r-1][c] == 1) num_neighbors++;
                if (board[r+1][c] == 1) num_neighbors++;
                if (board[r][c-1] == 1) num_neighbors++;
                if (board[r][c+1] == 1) num_neighbors++;

                // Apply the Game of Life rules
                if (board[r][c] == 0 && num_neighbors == 3) board[r][c] = 1;
                else if (board[r][c] == 1 && (num_neighbors < 2 || num_neighbors > 3)) board[r][c] = 0;
            }
        }

        // Increment the number of generations
        generations++;
    }

    // Print the final board
    for (int r = 0; r < 10; r++)
    {
        for (int c = 0; c < 10; c++)
        {
            printf("%d ", board[r][c]);
        }
        printf("\n");
    }

    return 0;
}