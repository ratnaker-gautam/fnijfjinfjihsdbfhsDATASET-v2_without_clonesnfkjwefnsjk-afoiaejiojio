//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>

void main()
{
    system("clear");
    printf("The fog hangs thick in the streets of London...\n");
    printf("You are Sherlock Holmes, and the mystery unfolds...\n\n");

    // Create a 2D array to represent the game board
    int board[6][6] = {{0, 0, 0, 0, 0, 0},
                              {0, 1, 1, 0, 0, 0},
                              {0, 1, 1, 1, 0, 0},
                              {0, 0, 1, 0, 0, 0},
                              {0, 0, 1, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0}};

    // Define the rules of the game
    int rules[] = {
        // Survival rules
        1,  // If the cell is alive and has at least one neighbor, it survives.
        2,  // If the cell is dead and has exactly one live neighbor, it becomes alive.

        // Death rules
        -1,  // If the cell is alive and has no neighbors, it dies.
        -2  // If the cell is dead and has more than one live neighbor, it dies.
    };

    // Iterate over the game board and apply the rules
    for (int r = 0; r < 6; r++)
    {
        for (int c = 0; c < 6; c++)
        {
            int num_neighbors = 0;

            // Check the neighbors of the current cell
            for (int dr = -1; dr <= 1; dr++)
            {
                for (int dc = -1; dc <= 1; dc++)
                {
                    if (board[r + dr][c + dc] && board[r + dr][c + dc] != 0)
                    {
                        num_neighbors++;
                    }
                }
            }

            // Apply the rules to the current cell
            if (board[r][c] == 1 && num_neighbors == 0)
            {
                board[r][c] = 0;
            }
            else if (board[r][c] == 0 && num_neighbors == 1)
            {
                board[r][c] = 1;
            }
        }
    }

    // Print the game board
    for (int r = 0; r < 6; r++)
    {
        for (int c = 0; c < 6; c++)
        {
            printf("%d ", board[r][c]);
        }
        printf("\n");
    }

    printf("The mystery is solved... Can you guess what happened?\n");

    return 0;
}