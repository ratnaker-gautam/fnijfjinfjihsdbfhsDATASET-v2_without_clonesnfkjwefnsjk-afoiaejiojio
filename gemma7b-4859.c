//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>

int main()
{
    // Define the bingo card
    int bingoCard[5][5] = {{0, 0, 1, 0, 0},
                              {0, 1, 0, 0, 0},
                              {1, 0, 0, 0, 0},
                              {0, 0, 0, 0, 1},
                              {0, 0, 0, 1, 0}};

    // Generate the bingo numbers
    int bingoNumbers[10] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

    // Draw the numbers
    for (int i = 0; i < 10; i++)
    {
        int number = bingoNumbers[i];

        // Check if the number is on the bingo card
        for (int r = 0; r < 5; r++)
        {
            for (int c = 0; c < 5; c++)
            {
                if (bingoCard[r][c] == number)
                {
                    // Mark the number as called
                    bingoCard[r][c] = -1;

                    // Print the number
                    printf("%d ", number);
                }
            }
        }

        // Print a newline
        printf("\n");
    }

    // Check if the player has won
    int won = 0;
    for (int r = 0; r < 5; r++)
    {
        for (int c = 0; c < 5; c++)
        {
            if (bingoCard[r][c] == -1)
            {
                won = 1;
            }
        }
    }

    // Print the winner
    if (won)
    {
        printf("Congratulations! You have won!");
    }

    return 0;
}