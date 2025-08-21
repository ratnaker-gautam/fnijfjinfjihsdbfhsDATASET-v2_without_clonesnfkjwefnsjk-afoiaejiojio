//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>

#define MAX 20

int main()
{
    int **board = (int **)malloc(MAX * sizeof(int *));
    for (int i = 0; i < MAX; i++)
    {
        board[i] = (int *)malloc(MAX * sizeof(int));
    }

    // Initialize the board
    for (int i = 0; i < MAX; i++)
    {
        for (int j = 0; j < MAX; j++)
        {
            board[i][j] = 0;
        }
    }

    // Game loop
    while (1)
    {
        // Get the next generation
        nextGeneration(board);

        // Print the board
        printBoard(board);

        // Check if the game is over
        if (isGameOver(board))
        {
            break;
        }

        // Pause
        sleep(1);
    }

    // Free the memory
    for (int i = 0; i < MAX; i++)
    {
        free(board[i]);
    }
    free(board);

    return 0;
}

void nextGeneration(int **board)
{
    // Calculate the next generation of cells
    for (int i = 0; i < MAX; i++)
    {
        for (int j = 0; j < MAX; j++)
        {
            int numNeighbors = getNumberOfNeighbors(board, i, j);

            if (numNeighbors == 3)
            {
                board[i][j] = 1;
            }
            else if (numNeighbors == 2)
            {
                board[i][j] = board[i][j] ? 1 : 0;
            }
        }
    }
}

void printBoard(int **board)
{
    for (int i = 0; i < MAX; i++)
    {
        for (int j = 0; j < MAX; j++)
        {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int isGameOver(int **board)
{
    for (int i = 0; i < MAX; i++)
    {
        for (int j = 0; j < MAX; j++)
        {
            if (board[i][j] == 1)
            {
                return 0;
            }
        }
    }

    return 1;
}

int getNumberOfNeighbors(int **board, int i, int j)
{
    int numNeighbors = 0;

    // Check the north neighbor
    if (board[i - 1][j] == 1)
    {
        numNeighbors++;
    }

    // Check the south neighbor
    if (board[i + 1][j] == 1)
    {
        numNeighbors++;
    }

    // Check the east neighbor
    if (board[i][j + 1] == 1)
    {
        numNeighbors++;
    }

    // Check the west neighbor
    if (board[i][j - 1] == 1)
    {
        numNeighbors++;
    }

    // Check the diagonal neighbor above
    if (board[i - 1][j - 1] == 1)
    {
        numNeighbors++;
    }

    // Check the diagonal neighbor below
    if (board[i + 1][j + 1] == 1)
    {
        numNeighbors++;
    }

    return numNeighbors;
}