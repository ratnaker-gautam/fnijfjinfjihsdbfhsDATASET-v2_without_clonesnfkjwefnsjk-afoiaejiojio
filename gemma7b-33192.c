//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    // Seed the random number generator
    srand(time(NULL));

    // Create a 5x5 bingo card
    int card[25] = {0};
    for (int i = 0; i < 25; i++)
    {
        card[i] = rand() % 10 + 1;
    }

    // Print the bingo card
    printf("Your bingo card:\n");
    for (int i = 0; i < 5; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            printf("%d ", card[i * 5 + j]);
        }
        printf("\n");
    }

    // Draw the winning number
    int winning_number = rand() % 10 + 1;

    // Check if the player has won
    int won = 0;
    for (int i = 0; i < 25; i++)
    {
        if (card[i] == winning_number)
        {
            won = 1;
        }
    }

    // Print the winning number
    printf("The winning number is: %d\n", winning_number);

    // Check if the player has won
    if (won)
    {
        printf("Congratulations! You have won!\n");
    }
    else
    {
        printf("Sorry, you have not won.\n");
    }

    return 0;
}