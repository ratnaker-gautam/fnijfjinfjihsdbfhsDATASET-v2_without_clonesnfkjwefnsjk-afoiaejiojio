//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM_BINGO_CARD 5
#define MAX_NUM_BALLS 10

int main()
{
    // Seed the random number generator
    srand(time(NULL));

    // Create a bingo card
    int bingoCard[MAX_NUM_BINGO_CARD][MAX_NUM_BALLS] = {{0}};

    // Generate the bingo balls
    int balls[MAX_NUM_BALLS] = {0};
    for (int i = 0; i < MAX_NUM_BALLS; i++)
    {
        balls[i] = rand() % MAX_NUM_BALLS + 1;
    }

    // Play the game
    int round = 1;
    while (!isBingo(bingoCard, balls))
    {
        // Draw a ball
        int drawnBall = balls[rand() % MAX_NUM_BALLS];

        // Mark the ball on the card
        bingoCard[drawnBall][round] = 1;

        // Print the ball
        printf("Ball drawn: %d\n", drawnBall);

        // Increment the round
        round++;
    }

    // Print the winning card
    printf("Winning card:\n");
    for (int i = 0; i < MAX_NUM_BINGO_CARD; i++)
    {
        for (int j = 0; j < MAX_NUM_BALLS; j++)
        {
            if (bingoCard[i][j] == 1)
            {
                printf("%d ", bingoCard[i][j]);
            }
            else
            {
                printf("  ");
            }
        }
        printf("\n");
    }

    // Congratulations!
    printf("Congratulations! You have won!\n");

    return 0;
}

int isBingo(int **bingoCard, int *balls)
{
    for (int i = 0; i < MAX_NUM_BINGO_CARD; i++)
    {
        for (int j = 0; j < MAX_NUM_BALLS; j++)
        {
            if (bingoCard[i][j] == 1)
            {
                for (int k = 0; k < MAX_NUM_BALLS; k++)
                {
                    if (balls[k] == bingoCard[i][j])
                    {
                        return 1;
                    }
                }
            }
        }
    }

    return 0;
}