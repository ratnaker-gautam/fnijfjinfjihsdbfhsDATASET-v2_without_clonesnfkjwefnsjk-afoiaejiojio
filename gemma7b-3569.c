//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>

void main()
{
    // Define a 5x5 Bingo Card
    int bingoCard[25] = {0, 0, 0, 0, 0,
                              0, 0, 0, 0, 0,
                              0, 0, 0, 0, 0,
                              0, 0, 0, 0, 0,
                              0, 0, 0, 0, 0};

    // Generate a random number between 1-25 for each number on the card
    for (int i = 0; i < 25; i++)
    {
        bingoCard[i] = rand() % 25 + 1;
    }

    // Print the bingo card
    printf("Your Bingo Card:\n");
    for (int i = 0; i < 5; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            printf("%d ", bingoCard[i * 5 + j]);
        }
        printf("\n");
    }

    // Check if the player has won
    int win = 0;
    for (int i = 0; i < 5; i++)
    {
        // Check if the player has won in a row
        if (bingoCard[i * 5] == bingoCard[i * 5 + 1] && bingoCard[i * 5] == bingoCard[i * 5 + 2] && bingoCard[i * 5] == bingoCard[i * 5 + 3] && bingoCard[i * 5] == bingoCard[i * 5 + 4])
        {
            win = 1;
        }

        // Check if the player has won in a column
        if (bingoCard[i] == bingoCard[i + 5] && bingoCard[i] == bingoCard[i + 10] && bingoCard[i] == bingoCard[i + 15] && bingoCard[i] == bingoCard[i + 20])
        {
            win = 1;
        }
    }

    // If the player has won, print a winning message
    if (win)
    {
        printf("You have won!\n");
    }
    else
    {
        printf("Sorry, you have not won.\n");
    }
}