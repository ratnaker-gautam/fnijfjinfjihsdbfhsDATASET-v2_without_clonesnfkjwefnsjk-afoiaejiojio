//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>

void main()
{
    system("clear");
    printf("Welcome to the Ultimate Bingo Simulator!\n");

    // Create a 5x5 bingo card
    int card[25] = {0};
    for (int i = 0; i < 25; i++)
    {
        card[i] = rand() % 10;
    }

    // Print the bingo card
    for (int i = 0; i < 5; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            printf("%d ", card[i * 5 + j]);
        }
        printf("\n");
    }

    // Draw a number
    int number = rand() % 10;

    // Check if the number is on the card
    for (int i = 0; i < 25; i++)
    {
        if (card[i] == number)
        {
            card[i] = -1;
        }
    }

    // Print the updated bingo card
    for (int i = 0; i < 5; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            printf("%d ", card[i * 5 + j]);
        }
        printf("\n");
    }

    // Check if the player has won
    int won = 0;
    for (int i = 0; i < 5; i++)
    {
        if (card[i * 5] == -1)
        {
            won = 1;
        }
    }

    // Print the winner's message
    if (won)
    {
        printf("Congratulations! You have won!\n");
    }
    else
    {
        printf("Sorry, you have not won.\n");
    }

    return;
}