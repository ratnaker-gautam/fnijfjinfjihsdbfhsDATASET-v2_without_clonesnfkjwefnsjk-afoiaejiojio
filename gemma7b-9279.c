//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    time_t t = time(NULL);
    srand(t);

    // Create a 5x5 bingo card
    int card[25] = {0};
    for (int i = 0; i < 25; i++)
    {
        card[i] = rand() % 90 + 1;
    }

    // Print the bingo card
    printf("Bingo Card:\n");
    for (int i = 0; i < 5; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            printf("%d ", card[i * 5 + j]);
        }
        printf("\n");
    }

    // Draw numbers
    int drawnNumbers[10] = {0};
    for (int i = 0; i < 10; i++)
    {
        drawnNumbers[i] = rand() % 90 + 1;
    }

    // Check if the numbers are on the card
    for (int i = 0; i < 10; i++)
    {
        for (int j = 0; j < 25; j++)
        {
            if (drawnNumbers[i] == card[j])
            {
                card[j] = -1;
            }
        }
    }

    // Print the winning numbers
    printf("Winning Numbers:\n");
    for (int i = 0; i < 10; i++)
    {
        printf("%d ", drawnNumbers[i]);
    }

    // Print if the player won
    if (card[0] == -1)
    {
        printf("\nYou won!");
    }
    else
    {
        printf("\nSorry, you lost.");
    }

    return 0;
}