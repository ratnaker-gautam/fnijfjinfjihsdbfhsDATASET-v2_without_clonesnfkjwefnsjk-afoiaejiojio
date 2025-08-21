//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 10

int main()
{
    // Seed random number generator
    srand(time(NULL));

    // Create a bingo card
    int bingoCard[MAX_NUM] = {0};

    // Generate numbers for the card
    for (int i = 0; i < MAX_NUM; i++)
    {
        bingoCard[i] = rand() % MAX_NUM + 1;
    }

    // Print the bingo card
    printf("Your bingo card:\n");
    for (int i = 0; i < MAX_NUM; i++)
    {
        printf("%d ", bingoCard[i]);
    }

    // Draw numbers from the ball
    int drawnNumbers[MAX_NUM] = {0};

    // Generate numbers for the draw
    for (int i = 0; i < MAX_NUM; i++)
    {
        drawnNumbers[i] = rand() % MAX_NUM + 1;
    }

    // Print the drawn numbers
    printf("\nDrawn numbers:\n");
    for (int i = 0; i < MAX_NUM; i++)
    {
        printf("%d ", drawnNumbers[i]);
    }

    // Check if the player has won
    int hasWon = 0;

    // Iterate over the columns
    for (int i = 0; i < MAX_NUM; i++)
    {
        // Check if all numbers in the column are drawn
        for (int j = 0; j < MAX_NUM; j++)
        {
            if (bingoCard[j] == drawnNumbers[i] && bingoCard[j] != 0)
            {
                bingoCard[j] = 0;
            }
        }

        // If all numbers in the column are drawn, the player has won
        if (bingoCard[i] == 0)
        {
            hasWon = 1;
        }
    }

    // Check if the player has won
    if (hasWon)
    {
        printf("\nYou have won!");
    }
    else
    {
        printf("\nSorry, you have not won.");
    }

    return 0;
}