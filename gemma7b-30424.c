//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>

// Define the bingo card
int main()
{
    // Create a 5x5 bingo card
    int card[5][5] = {{0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0}};

    // Generate the bingo numbers
    int numbers[25] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10,
                           11, 12, 13, 14, 15, 16,
                           17, 18, 19, 20, 21, 22,
                           23, 24, 25};

    // Shuffle the numbers
    srand(time(NULL));
    for (int i = 0; i < 25; i++)
    {
        int randomIndex = rand() % 25;
        int temp = numbers[i];
        numbers[i] = numbers[randomIndex];
        numbers[randomIndex] = temp;
    }

    // Mark the numbers on the card
    for (int i = 0; i < 25; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            for (int k = 0; k < 5; k++)
            {
                if (card[j][k] == numbers[i])
                {
                    card[j][k] = 1;
                }
            }
        }
    }

    // Check if the card is won
    int won = 0;
    for (int i = 0; i < 5; i++)
    {
        if (card[i][0] == 1 && card[i][1] == 1 && card[i][2] == 1 && card[i][3] == 1 && card[i][4] == 1)
        {
            won = 1;
        }
    }

    // If won, print the winning card
    if (won)
    {
        printf("You won! Your bingo card is:\n");
        for (int i = 0; i < 5; i++)
        {
            for (int j = 0; j < 5; j++)
            {
                printf("%d ", card[i][j]);
            }
            printf("\n");
        }
    }

    // Otherwise, print a message
    else
    {
        printf("Sorry, you did not win.\n");
    }

    return 0;
}