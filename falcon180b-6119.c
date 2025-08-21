//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 50
#define RANDOM_SEED 42

int board[SIZE][SIZE];

void initBoard()
{
    srand(RANDOM_SEED);
    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
        {
            board[i][j] = rand() % 2;
        }
    }
}

void printBoard()
{
    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
        {
            if (board[i][j] == 0)
            {
                printf(" ");
            }
            else
            {
                printf("*");
            }
        }
        printf("\n");
    }
}

void nextGeneration()
{
    int newBoard[SIZE][SIZE];
    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
        {
            int numNeighbors = 0;
            if (i > 0 && board[i - 1][j] == 1)
            {
                numNeighbors++;
            }
            if (j > 0 && board[i][j - 1] == 1)
            {
                numNeighbors++;
            }
            if (i < SIZE - 1 && board[i + 1][j] == 1)
            {
                numNeighbors++;
            }
            if (j < SIZE - 1 && board[i][j + 1] == 1)
            {
                numNeighbors++;
            }
            if (i > 0 && j > 0 && board[i - 1][j - 1] == 1)
            {
                numNeighbors++;
            }
            if (i > 0 && j < SIZE - 1 && board[i - 1][j + 1] == 1)
            {
                numNeighbors++;
            }
            if (i < SIZE - 1 && j > 0 && board[i + 1][j - 1] == 1)
            {
                numNeighbors++;
            }
            if (i < SIZE - 1 && j < SIZE - 1 && board[i + 1][j + 1] == 1)
            {
                numNeighbors++;
            }

            if (board[i][j] == 1 && (numNeighbors < 2 || numNeighbors > 3))
            {
                newBoard[i][j] = 0;
            }
            else if (board[i][j] == 0 && numNeighbors == 3)
            {
                newBoard[i][j] = 1;
            }
            else
            {
                newBoard[i][j] = board[i][j];
            }
        }
    }

    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
        {
            board[i][j] = newBoard[i][j];
        }
    }
}

int main()
{
    initBoard();
    printBoard();

    int generation = 0;
    while (1)
    {
        system("clear");
        printBoard();
        nextGeneration();
        generation++;
        printf("Generation %d\n", generation);
        usleep(100000);
    }

    return 0;
}