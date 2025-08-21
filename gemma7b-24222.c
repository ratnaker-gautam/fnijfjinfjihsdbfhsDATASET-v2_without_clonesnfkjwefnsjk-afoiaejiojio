//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>

int main()
{
    // Define a 5x5 bingo card
    int bingoCard[5][5] = {
        {0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0}
    };

    // Generate a random number between 1-25 for each number on the card
    for (int i = 0; i < 25; i++)
    {
        bingoCard[rand() % 5][rand() % 5] = rand() % 25 + 1;
    }

    // Print the bingo card
    for (int i = 0; i < 5; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            printf("%d ", bingoCard[i][j]);
        }
        printf("\n");
    }

    // Check if the player has won
    int win = 0;
    for (int i = 0; i < 5; i++)
    {
        // Check if the player has won in a row
        for (int j = 0; j < 5; j++)
        {
            if (bingoCard[i][j] == bingoCard[i][0] && bingoCard[i][j] != 0)
            {
                win = 1;
            }
        }

        // Check if the player has won in a column
        for (int j = 0; j < 5; j++)
        {
            if (bingoCard[0][j] == bingoCard[1][j] && bingoCard[0][j] != 0)
            {
                win = 1;
            }
        }

        // Check if the player has won in a diagonal
        if (bingoCard[0][0] == bingoCard[2][2] && bingoCard[0][0] != 0)
        {
            win = 1;
        }
    }

    // If the player has won, print a winning message
    if (win)
    {
        printf("You have won!");
    }
    else
    {
        printf("Sorry, you have not won.");
    }

    return 0;
}