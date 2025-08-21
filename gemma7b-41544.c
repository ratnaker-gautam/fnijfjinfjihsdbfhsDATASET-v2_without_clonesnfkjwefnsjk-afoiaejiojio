//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 10

int main()
{
    int i, j, k, l, num, count = 0, bingo = 0;
    char board[MAX_NUM][MAX_NUM] = {{0}};

    // Seed the random number generator
    srand(time(NULL));

    // Create the bingo card
    for (i = 0; i < MAX_NUM; i++)
    {
        for (j = 0; j < MAX_NUM; j++)
        {
            board[i][j] = rand() % MAX_NUM + 1;
        }
    }

    // Print the bingo card
    for (i = 0; i < MAX_NUM; i++)
    {
        for (j = 0; j < MAX_NUM; j++)
        {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    // Draw numbers
    for (k = 0; k < MAX_NUM; k++)
    {
        num = rand() % MAX_NUM + 1;

        // Check if the number is on the card
        for (i = 0; i < MAX_NUM; i++)
        {
            for (j = 0; j < MAX_NUM; j++)
            {
                if (board[i][j] == num)
                {
                    board[i][j] = 0;
                    count++;
                }
            }
        }

        // Check if the player has won
        if (count == MAX_NUM)
        {
            bingo = 1;
            break;
        }
    }

    // Print the winner
    if (bingo)
    {
        printf("Winner!\n");
    }
    else
    {
        printf("No winner.\n");
    }

    return 0;
}