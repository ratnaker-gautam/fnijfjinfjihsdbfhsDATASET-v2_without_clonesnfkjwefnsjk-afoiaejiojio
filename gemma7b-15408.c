//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

int main()
{
    // Seed the random number generator
    srand(time(NULL));

    // Create a bingo card
    int card[MAX_NUM] = {0};

    // Fill the card with random numbers
    for (int i = 0; i < MAX_NUM; i++)
    {
        card[i] = rand() % MAX_NUM + 1;
    }

    // Print the bingo card
    printf("Your bingo card:\n");
    for (int i = 0; i < MAX_NUM; i++)
    {
        printf("%d ", card[i]);
    }

    // Draw a number
    int number = rand() % MAX_NUM + 1;

    // Check if the number is on the card
    int is_won = 0;
    for (int i = 0; i < MAX_NUM; i++)
    {
        if (card[i] == number)
        {
            card[i] = -1;
            is_won = 1;
        }
    }

    // Print the winning number
    if (is_won)
    {
        printf("\nYou won! The winning number is: %d", number);
    }
    else
    {
        printf("\nSorry, you lost. The winning number is: %d", number);
    }

    return 0;
}