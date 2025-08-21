//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 20

int main()
{
    int board[MAX_SIZE][MAX_SIZE] = {{0}};
    int x, y, n, i, j;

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

    // Place the cells
    printf("Enter the coordinates of the cells to be alive (separated by commas): ");
    scanf("%d, %d", &x, &y);

    board[x][y] = 1;

    // Simulate the game of life
    for (i = 0; i < MAX_SIZE; i++)
    {
        for (j = 0; j < MAX_SIZE; j++)
        {
            int num_alive = 0;

            // Check the neighbors of the cell
            if (board[i-1][j] == 1) num_alive++;
            if (board[i+1][j] == 1) num_alive++;
            if (board[i][j-1] == 1) num_alive++;
            if (board[i][j+1] == 1) num_alive++;

            // Apply the rules of life
            if (board[i][j] == 1 && num_alive < 2) board[i][j] = 0;
            if (board[i][j] == 0 && num_alive == 3) board[i][j] = 1;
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