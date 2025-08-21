//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    // Declare variables
    int i, j, k, num, bingoCard[5][5], win = 0;
    char c;

    // Seed random number generator
    srand(time(NULL));

    // Create bingo card
    for (i = 0; i < 5; i++)
    {
        for (j = 0; j < 5; j++)
        {
            bingoCard[i][j] = rand() % 90 + 1;
        }
    }

    // Print bingo card
    printf("Your Bingo Card:\n");
    for (i = 0; i < 5; i++)
    {
        for (j = 0; j < 5; j++)
        {
            printf("%d ", bingoCard[i][j]);
        }
        printf("\n");
    }

    // Draw numbers
    printf("Numbers drawn:\n");
    for (k = 0; k < 10; k++)
    {
        num = rand() % 90 + 1;
        printf("%d ", num);
    }

    // Check for win
    for (i = 0; i < 5; i++)
    {
        for (j = 0; j < 5; j++)
        {
            if (bingoCard[i][j] == num)
            {
                bingoCard[i][j] = -1;
            }
        }
    }

    // Print winning numbers
    printf("Your winning numbers:\n");
    for (i = 0; i < 5; i++)
    {
        for (j = 0; j < 5; j++)
        {
            if (bingoCard[i][j] == -1)
            {
                printf("%d ", bingoCard[i][j]);
            }
        }
    }

    // Check if won
    if (bingoCard[0][0] == -1 || bingoCard[0][1] == -1 || bingoCard[0][2] == -1
        || bingoCard[0][3] == -1 || bingoCard[0][4] == -1
        || bingoCard[1][0] == -1 || bingoCard[1][1] == -1 || bingoCard[1][2] == -1
        || bingoCard[1][3] == -1 || bingoCard[1][4] == -1
        || bingoCard[2][0] == -1 || bingoCard[2][1] == -1 || bingoCard[2][2] == -1
        || bingoCard[2][3] == -1 || bingoCard[2][4] == -1
        || bingoCard[3][0] == -1 || bingoCard[3][1] == -1 || bingoCard[3][2] == -1
        || bingoCard[3][3] == -1 || bingoCard[3][4] == -1
        || bingoCard[4][0] == -1 || bingoCard[4][1] == -1 || bingoCard[4][2] == -1
        || bingoCard[4][3] == -1 || bingoCard[4][4] == -1)
    {
        win = 1;
    }

    // Print win or lose
    if (win)
    {
        printf("Congratulations! You won!");
    }
    else
    {
        printf("Sorry, you lose.");
    }

    return 0;
}