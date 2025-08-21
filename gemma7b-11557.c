//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: portable
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 10

int main()
{
    int **board = NULL;
    int rows, cols;

    // Allocate memory for the board
    board = (int **)malloc(MAX_SIZE * sizeof(int *));
    for (rows = 0; rows < MAX_SIZE; rows++)
    {
        board[rows] = (int *)malloc(MAX_SIZE * sizeof(int));
    }

    // Initialize the board
    for (rows = 0; rows < MAX_SIZE; rows++)
    {
        for (cols = 0; cols < MAX_SIZE; cols++)
        {
            board[rows][cols] = 0;
        }
    }

    // Game loop
    while (1)
    {
        // Get the next generation
        getNextGeneration(board);

        // Print the board
        printBoard(board);

        // Check if the game is over
        if (isGameOver(board))
        {
            break;
        }
    }

    // Free the memory
    for (rows = 0; rows < MAX_SIZE; rows++)
    {
        free(board[rows]);
    }
    free(board);

    return 0;
}

void getNextGeneration(int **board)
{
    // Calculate the next generation
    for (int rows = 0; rows < MAX_SIZE; rows++)
    {
        for (int cols = 0; cols < MAX_SIZE; cols++)
        {
            int neighbors = countNeighbors(board, rows, cols);
            if (neighbors < 2)
            {
                board[rows][cols] = 0;
            }
            else if (neighbors > 3)
            {
                board[rows][cols] = 0;
            }
            else
            {
                board[rows][cols] = 1;
            }
        }
    }
}

void printBoard(int **board)
{
    // Print the board
    for (int rows = 0; rows < MAX_SIZE; rows++)
    {
        for (int cols = 0; cols < MAX_SIZE; cols++)
        {
            printf("%d ", board[rows][cols]);
        }
        printf("\n");
    }
}

int isGameOver(int **board)
{
    // Check if any cells are alive
    for (int rows = 0; rows < MAX_SIZE; rows++)
    {
        for (int cols = 0; cols < MAX_SIZE; cols++)
        {
            if (board[rows][cols] == 1)
            {
                return 0;
            }
        }
    }

    return 1;
}

int countNeighbors(int **board, int rows, int cols)
{
    // Count the number of neighbors
    int neighbors = 0;
    for (int r = -1; r <= 1; r++)
    {
        for (int c = -1; c <= 1; c++)
        {
            if (r == 0 && c == 0)
            {
                continue;
            }
            if (board[rows + r][cols + c] == 1)
            {
                neighbors++;
            }
        }
    }

    return neighbors;
}