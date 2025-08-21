//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 10

int main()
{
    int board[MAX_SIZE][MAX_SIZE] = {{0}};
    int i, j, k, l, r, c, seed;

    seed = time(NULL);
    srand(seed);

    // Create a random board
    for (i = 0; i < MAX_SIZE; i++)
    {
        for (j = 0; j < MAX_SIZE; j++)
        {
            board[i][j] = rand() % 2;
        }
    }

    // Paranoia: Check for suspicious patterns
    for (i = 0; i < MAX_SIZE; i++)
    {
        for (j = 0; j < MAX_SIZE; j++)
        {
            // Leftward check
            for (k = j - 1; k >= 0 && board[i][k] == board[i][j]; k--)
            {
                board[i][k] = 1;
            }

            // Rightward check
            for (k = j + 1; k < MAX_SIZE && board[i][k] == board[i][j]; k++)
            {
                board[i][k] = 1;
            }

            // Upward check
            for (k = i - 1; k >= 0 && board[k][j] == board[i][j]; k--)
            {
                board[k][j] = 1;
            }

            // Downward check
            for (k = i + 1; k < MAX_SIZE && board[k][j] == board[i][j]; k++)
            {
                board[k][j] = 1;
            }
        }
    }

    // Display the paranoia-stricken board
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