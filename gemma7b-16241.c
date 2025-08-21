//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void main()
{
    // Declare variables
    int numPlayers = 2;
    int ballsDrawn = 0;
    int bingoCard[5][5] = {{0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0}};

    // Seed the random number generator
    srand(time(NULL));

    // Create the bingo balls
    int bingoBalls[40] = {0};
    for (int i = 0; i < 40; i++)
    {
        bingoBalls[i] = rand() % 25 + 1;
    }

    // Draw the balls
    for (int i = 0; i < ballsDrawn; i++)
    {
        int ballNumber = bingoBalls[i];

        // Check if the ball number has been called
        for (int row = 0; row < 5; row++)
        {
            for (int col = 0; col < 5; col++)
            {
                if (bingoCard[row][col] == ballNumber)
                {
                    bingoCard[row][col] = -1;
                }
            }
        }

        // Print the ball number
        printf("%d ", ballNumber);
    }

    // Check if anyone has won
    for (int row = 0; row < 5; row++)
    {
        for (int col = 0; col < 5; col++)
        {
            if (bingoCard[row][col] == -1)
            {
                printf("Winner!");
                exit(0);
            }
        }
    }

    // No winner
    printf("Sorry, no winner!");
    exit(0);
}