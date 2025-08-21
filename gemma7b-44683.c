//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>

#define MAX 20

int main()
{
    int board[MAX][MAX];
    int i, j, k, l;

    // Initialize the board
    for (i = 0; i < MAX; i++)
    {
        for (j = 0; j < MAX; j++)
        {
            board[i][j] = 0;
        }
    }

    // Create a random game of life
    for (k = 0; k < 10; k++)
    {
        i = rand() % MAX;
        j = rand() % MAX;
        board[i][j] = 1;
    }

    // Simulate the game of life
    for (l = 0; l < 10; l++)
    {
        for (i = 0; i < MAX; i++)
        {
            for (j = 0; j < MAX; j++)
            {
                int neighbors = 0;
                if (board[i-1][j] == 1) neighbors++;
                if (board[i+1][j] == 1) neighbors++;
                if (board[i][j-1] == 1) neighbors++;
                if (board[i][j+1] == 1) neighbors++;

                if (board[i][j] == 1 && neighbors < 2) board[i][j] = 0;
                if (board[i][j] == 0 && neighbors == 3) board[i][j] = 1;
            }
        }
    }

    // Print the final board
    for (i = 0; i < MAX; i++)
    {
        for (j = 0; j < MAX; j++)
        {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    return 0;
}