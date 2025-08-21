//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    int i, j, k, l, num, bingo_card[5][5] = {{0}}, win_card[5][5] = {{0}}, bingo_ball[10] = {0};

    // Generating a random number for each ball
    for (k = 0; k < 10; k++)
    {
        bingo_ball[k] = rand() % 49 + 1;
    }

    // Creating a bingo card
    for (i = 0; i < 5; i++)
    {
        for (j = 0; j < 5; j++)
        {
            bingo_card[i][j] = rand() % 49 + 1;
        }
    }

    // Checking if the player has won
    for (l = 0; l < 10; l++)
    {
        for (i = 0; i < 5; i++)
        {
            for (j = 0; j < 5; j++)
            {
                if (bingo_card[i][j] == bingo_ball[l])
                {
                    win_card[i][j] = 1;
                }
            }
        }

        if (win_card[2][2] == 1)
        {
            printf("Congratulations! You have won!\n");
            break;
        }
    }

    // If the player has not won, print the message
    if (l == 10)
    {
        printf("Sorry, you have not won.\n");
    }

    return 0;
}