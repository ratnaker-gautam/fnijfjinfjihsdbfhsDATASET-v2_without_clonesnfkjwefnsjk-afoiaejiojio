//Gemma-7B DATASET v1.0 Category: Percolation Simulator ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 20
#define MAX_SIM_ITERATIONS 1000

int main()
{
    // Allocate memory for the board
    int **board = (int *)malloc(BOARD_SIZE * sizeof(int *));
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        board[i] = (int *)malloc(BOARD_SIZE * sizeof(int));
    }

    // Initialize the board
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        for (int j = 0; j < BOARD_SIZE; j++)
        {
            board[i][j] = 0;
        }
    }

    // Simulate percolation
    int num_iterations = 0;
    while (num_iterations < MAX_SIM_ITERATIONS)
    {
        // Randomly select a cell
        int x = rand() % BOARD_SIZE;
        int y = rand() % BOARD_SIZE;

        // If the cell is not already saturated and there is a chance of saturation
        if (board[x][y] == 0 && rand() % 2 == 0)
        {
            // Saturate the cell
            board[x][y] = 1;

            // Check if the cell is a boundary cell
            if (x == 0 || x == BOARD_SIZE - 1 || y == 0 || y == BOARD_SIZE - 1)
            {
                // Flood the cell
                flood(board, x, y);
            }
        }

        num_iterations++;
    }

    // Free the memory
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        free(board[i]);
    }
    free(board);

    return 0;
}

void flood(int **board, int x, int y)
{
    // If the cell is not already saturated or it is a boundary cell, return
    if (board[x][y] != 0 || x == 0 || x == BOARD_SIZE - 1 || y == 0 || y == BOARD_SIZE - 1)
    {
        return;
    }

    // Saturate the cell
    board[x][y] = 1;

    // Flood the neighboring cells
    flood(board, x - 1, y);
    flood(board, x + 1, y);
    flood(board, x, y - 1);
    flood(board, x, y + 1);
}