//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 25

int main()
{
    // Seed the random number generator
    srand(time(NULL));

    // Create a bingo card
    int bingo_card[MAX_NUM] = {0};

    // Fill the bingo card with random numbers
    for (int i = 0; i < MAX_NUM; i++)
    {
        bingo_card[i] = rand() % MAX_NUM + 1;
    }

    // Print the bingo card
    printf("Your bingo card:\n");
    for (int i = 0; i < MAX_NUM; i++)
    {
        printf("%d ", bingo_card[i]);
    }

    // Draw the winning number
    int winning_number = rand() % MAX_NUM + 1;

    // Check if the player has won
    int has_won = 0;
    for (int i = 0; i < MAX_NUM; i++)
    {
        if (bingo_card[i] == winning_number)
        {
            has_won = 1;
        }
    }

    // Print the winning number
    printf("\nThe winning number is: %d", winning_number);

    // Check if the player has won
    if (has_won)
    {
        printf("\nCongratulations! You have won!");
    }
    else
    {
        printf("\nSorry, you have not won.");
    }

    return 0;
}