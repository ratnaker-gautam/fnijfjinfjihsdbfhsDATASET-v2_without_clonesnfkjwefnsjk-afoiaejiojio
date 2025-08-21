//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: curious
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 20

int main()
{
    int board[MAX_SIZE][MAX_SIZE] = {{0}};
    int i, j, k, l;

    // Seed the random number generator
    srand(time(NULL));

    // Create a random board
    for (i = 0; i < MAX_SIZE; i++)
    {
        for (j = 0; j < MAX_SIZE; j++)
        {
            board[i][j] = rand() % 2;
        }
    }

    // Print the board
    for (i = 0; i < MAX_SIZE; i++)
    {
        for (j = 0; j < MAX_SIZE; j++)
        {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    // Calculate the number of neighbors for each cell
    for (i = 0; i < MAX_SIZE; i++)
    {
        for (j = 0; j < MAX_SIZE; j++)
        {
            k = 0;
            l = -1;
            while (l++ < 3)
            {
                if (board[i - 1][j] && board[i - 1][j] != 2)
                    k++;
                if (board[i + 1][j] && board[i + 1][j] != 2)
                    k++;
                if (board[i][j - 1] && board[i][j - 1] != 2)
                    k++;
                if (board[i][j + 1] && board[i][j + 1] != 2)
                    k++;
            }
            board[i][j] = k;
        }
    }

    // Apply the Game of Life rules
    for (i = 0; i < MAX_SIZE; i++)
    {
        for (j = 0; j < MAX_SIZE; j++)
        {
            if (board[i][j] == 2)
            {
                board[i][j] = 0;
            }
            else if (board[i][j] == 0 && board[i][j] >= 3)
            {
                board[i][j] = 1;
            }
        }
    }

    // Print the updated board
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