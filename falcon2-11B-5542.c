//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define ROWS 30
#define COLS 30

int main(void)
{
    srand(time(0));

    int i, j;
    int board[ROWS][COLS] = {0};

    // Set up the initial board state
    for (i = 0; i < ROWS; i++)
    {
        for (j = 0; j < COLS; j++)
        {
            int r = rand() % 2;
            board[i][j] = r;
        }
    }

    // Print the initial board state
    printf("Initial board state:\n");
    for (i = 0; i < ROWS; i++)
    {
        for (j = 0; j < COLS; j++)
        {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    // Run the game of life
    int generation = 0;
    while (1)
    {
        // Calculate the next generation
        for (i = 0; i < ROWS; i++)
        {
            for (j = 0; j < COLS; j++)
            {
                int neighbors = 0;

                // Count the number of live neighbors
                if (i > 0)
                {
                    neighbors += board[i - 1][j];
                }
                if (i < ROWS - 1)
                {
                    neighbors += board[i + 1][j];
                }
                if (j > 0)
                {
                    neighbors += board[i][j - 1];
                }
                if (j < COLS - 1)
                {
                    neighbors += board[i][j + 1];
                }

                // Update the cell's state
                if (board[i][j] == 1 && (neighbors == 2 || neighbors == 3))
                {
                    board[i][j] = 1;
                }
                else if (board[i][j] == 0 && neighbors == 3)
                {
                    board[i][j] = 1;
                }
                else
                {
                    board[i][j] = 0;
                }
            }
        }

        // Print the next generation
        printf("\nGeneration %d:\n", generation++);
        for (i = 0; i < ROWS; i++)
        {
            for (j = 0; j < COLS; j++)
            {
                printf("%d ", board[i][j]);
            }
            printf("\n");
        }

        // Wait for a key press
        int c;
        scanf("%c", &c);
    }
}