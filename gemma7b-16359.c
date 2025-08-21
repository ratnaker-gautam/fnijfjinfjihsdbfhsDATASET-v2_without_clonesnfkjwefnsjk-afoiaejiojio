//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 20

int main()
{
    int **board = NULL;
    int size = 0;
    int generation = 0;

    // Allocate memory for the board
    board = (int **)malloc(MAX_SIZE * sizeof(int *));
    for (int i = 0; i < MAX_SIZE; i++)
    {
        board[i] = (int *)malloc(MAX_SIZE * sizeof(int));
    }

    // Initialize the board
    size = 5;
    for (int i = 0; i < size; i++)
    {
        for (int j = 0; j < size; j++)
        {
            board[i][j] = 0;
        }
    }

    // Set some cells to 1
    board[2][2] = 1;
    board[2][3] = 1;
    board[3][2] = 1;

    // Game loop
    while (1)
    {
        // Calculate the next generation
        calculateNextGeneration(board, size, generation);

        // Print the board
        printBoard(board, size);

        // Check if the game is over
        if (checkGameOver(board, size))
        {
            break;
        }

        // Increment the generation
        generation++;
    }

    // Free the memory
    for (int i = 0; i < MAX_SIZE; i++)
    {
        free(board[i]);
    }
    free(board);

    return 0;
}

void calculateNextGeneration(int **board, int size, int generation)
{
    int **nextBoard = NULL;
    int nextSize = size;

    // Allocate memory for the next board
    nextBoard = (int **)malloc(nextSize * sizeof(int *));
    for (int i = 0; i < nextSize; i++)
    {
        nextBoard[i] = (int *)malloc(nextSize * sizeof(int));
    }

    // Calculate the next generation
    for (int i = 0; i < nextSize; i++)
    {
        for (int j = 0; j < nextSize; j++)
        {
            int numNeighbors = calculateNumNeighbors(board, size, i, j);
            if (numNeighbors == 3)
            {
                nextBoard[i][j] = 1;
            }
            else
            {
                nextBoard[i][j] = 0;
            }
        }
    }

    // Free the memory
    for (int i = 0; i < nextSize; i++)
    {
        free(nextBoard[i]);
    }
    free(nextBoard);

    // Copy the next generation to the board
    for (int i = 0; i < size; i++)
    {
        for (int j = 0; j < size; j++)
        {
            board[i][j] = nextBoard[i][j];
        }
    }
}

void printBoard(int **board, int size)
{
    for (int i = 0; i < size; i++)
    {
        for (int j = 0; j < size; j++)
        {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int checkGameOver(int **board, int size)
{
    for (int i = 0; i < size; i++)
    {
        for (int j = 0; j < size; j++)
        {
            if (board[i][j] == 1)
            {
                return 0;
            }
        }
    }

    return 1;
}

int calculateNumNeighbors(int **board, int size, int i, int j)
{
    int numNeighbors = 0;

    // Check the cell above
    if (i > 0)
    {
        if (board[i - 1][j] == 1)
        {
            numNeighbors++;
        }
    }

    // Check the cell below
    if (i < size - 1)
    {
        if (board[i + 1][j] == 1)
        {
            numNeighbors++;
        }
    }

    // Check the cell to the left
    if (j > 0)
    {
        if (board[i][j - 1] == 1)
        {
            numNeighbors++;
        }
    }

    // Check the cell to the right
    if (j < size - 1)
    {
        if (board[i][j + 1] == 1)
        {
            numNeighbors++;
        }
    }

    // Check the cell diagonally above
    if (i > 0 && j > 0)
    {
        if (board[i - 1][j - 1] == 1)
        {
            numNeighbors++;
        }
    }

    // Check the cell diagonally below
    if (i < size - 1 && j < size - 1)
    {
        if (board[i + 1][j + 1] == 1)
        {
            numNeighbors++;
        }
    }

    return numNeighbors;
}