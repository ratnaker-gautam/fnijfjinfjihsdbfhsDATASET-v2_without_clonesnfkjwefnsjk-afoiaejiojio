//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: immersive
#include <stdio.h>
#include <stdlib.h>

void main()
{
    system("clear");
    printf("Welcome to the Immersive Bingo Simulator!\n");

    // Create a 5x5 Bingo Card
    int bingoCard[25] = {0};
    for(int i = 0; i < 25; i++)
    {
        bingoCard[i] = rand() % 10 + 1;
    }

    // Print the Bingo Card
    printf("Your Bingo Card:\n");
    for(int i = 0; i < 5; i++)
    {
        for(int j = 0; j < 5; j++)
        {
            printf("%d ", bingoCard[i * 5 + j]);
        }
        printf("\n");
    }

    // Draw the Bingo Balls
    int ballsDrawn = 0;
    while(ballsDrawn < 5)
    {
        // Generate a random number between 1 and 10
        int ballNumber = rand() % 10 + 1;

        // Check if the ball number has already been drawn
        if(bingoCard[ballNumber] == 0)
        {
            // Mark the ball number as drawn
            bingoCard[ballNumber] = 1;

            // Print the ball number
            printf("Ball drawn: %d\n", ballNumber);

            // Increment the number of balls drawn
            ballsDrawn++;
        }
    }

    // Check if the player has won
    int hasWon = 0;
    for(int i = 0; i < 5; i++)
    {
        if(bingoCard[i * 5] == 5)
        {
            hasWon = 1;
        }
    }

    // Print the winner message
    if(hasWon)
    {
        printf("Congratulations! You have won!\n");
    }
    else
    {
        printf("Sorry, you have not won.\n");
    }

    return 0;
}