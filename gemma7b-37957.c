//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>

#define MAX 10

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
        // Get the next state of the board
        getNextState(board);

        // Print the board
        printBoard(board);

        // Check if the game is over
        if (isGameOver(board))
        {
            break;
        }
    }

    // Free the memory
    for (int i = 0; i < MAX; i++)
    {
        free(board[i]);
    }
    free(board);

    return 0;
}

void getNextState(int **board)
{
    // Calculate the next state of each cell
    for (int i = 0; i < MAX; i++)
    {
        for (int j = 0; j < MAX; j++)
        {
            int numNeighbors = getNumberOfNeighbors(board, i, j);
            if (numNeighbors == 3)
            {
                board[i][j] = 1;
            }
            else
            {
                board[i][j] = 0;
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
    // Check if there are any living cells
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
    for (int x = -1; x <= 1; x++)
    {
        for (int y = -1; y <= 1; y++)
        {
            if (x == 0 && y == 0)
            {
                continue;
            }
            if (board[i + x][j + y] == 1)
            {
                numNeighbors++;
            }
        }
    }

    return numNeighbors;
}