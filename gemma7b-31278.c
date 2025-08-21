//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: medieval
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 20

int main()
{
    int board[MAX_SIZE][MAX_SIZE];
    int x, y, i, j, n, alive_cells = 0;

    // Initialize the board
    for (i = 0; i < MAX_SIZE; i++)
    {
        for (j = 0; j < MAX_SIZE; j++)
        {
            board[i][j] = 0;
        }
    }

    // Get the number of cells to be alive
    printf("Enter the number of cells to be alive: ");
    scanf("%d", &n);

    // Place the alive cells
    for (i = 0; i < n; i++)
    {
        printf("Enter the x and y coordinates of the alive cell: ");
        scanf("%d %d", &x, &y);

        board[x][y] = 1;
    }

    // Simulate the game of life
    for (i = 0; i < MAX_SIZE; i++)
    {
        for (j = 0; j < MAX_SIZE; j++)
        {
            int num_alive_neighbors = 0;

            // Check the number of alive neighbors
            for (int r = -1; r <= 1; r++)
            {
                for (int c = -1; c <= 1; c++)
                {
                    if (board[r][c] == 1 && r != 0 && c != 0)
                    {
                        num_alive_neighbors++;
                    }
                }
            }

            // Update the cell's state
            if (board[i][j] == 1)
            {
                if (num_alive_neighbors < 2)
                {
                    board[i][j] = 0;
                }
            }
            else
            {
                if (num_alive_neighbors == 3)
                {
                    board[i][j] = 1;
                }
            }
        }
    }

    // Print the final board
    for (i = 0; i < MAX_SIZE; i++)
    {
        for (j = 0; j < MAX_SIZE; j++)
        {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    return 0;
}