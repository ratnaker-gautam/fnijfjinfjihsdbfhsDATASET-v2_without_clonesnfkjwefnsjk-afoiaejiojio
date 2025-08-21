//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: happy
#include <stdio.h>
#include <stdlib.h>

#define MAX 10

int main()
{
    int board[MAX][MAX];
    int i, j, k, l, r, c, n;

    // Initialize the board
    for(i = 0; i < MAX; i++)
    {
        for(j = 0; j < MAX; j++)
        {
            board[i][j] = 0;
        }
    }

    // Create a random pattern
    for(i = 0; i < MAX; i++)
    {
        for(j = 0; j < MAX; j++)
        {
            board[i][j] = rand() % 2;
        }
    }

    // Print the board
    for(i = 0; i < MAX; i++)
    {
        for(j = 0; j < MAX; j++)
        {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    // Simulate the game of life
    for(n = 0; n < 10; n++)
    {
        // Calculate the number of neighbors for each cell
        for(i = 0; i < MAX; i++)
        {
            for(j = 0; j < MAX; j++)
            {
                r = i - 1;
                l = i + 1;
                c = j - 1;
                k = j + 1;

                board[i][j] = 0;
                if(board[r][c] == 1) board[i][j]++;
                if(board[l][c] == 1) board[i][j]++;
                if(board[r][k] == 1) board[i][j]++;
                if(board[l][k] == 1) board[i][j]++;
            }
        }

        // Update the board
        for(i = 0; i < MAX; i++)
        {
            for(j = 0; j < MAX; j++)
            {
                if(board[i][j] < 2) board[i][j] = 0;
                else board[i][j] = 1;
            }
        }

        // Print the board
        for(i = 0; i < MAX; i++)
        {
            for(j = 0; j < MAX; j++)
            {
                printf("%d ", board[i][j]);
            }
            printf("\n");
        }
    }

    return 0;
}