//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: funny
#include <stdio.h>
#include <stdlib.h>

int main()
{
    system("clear");
    printf("Welcome to the C Bingo Simulator!\n\n");

    // Create a 5x5 bingo card
    int board[5][5] = {{0, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0}};

    // Generate 20 random numbers
    int numbers[20] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10,
                        11, 12, 13, 14, 15, 16, 17, 18,
                        19, 20};

    // Mark numbers on the bingo card
    for (int i = 0; i < 20; i++)
    {
        int number = numbers[i];
        for (int r = 0; r < 5; r++)
        {
            for (int c = 0; c < 5; c++)
            {
                if (board[r][c] == number)
                {
                    board[r][c] = -1;
                }
            }
        }
    }

    // Check if anyone won
    int winner = 0;
    for (int r = 0; r < 5; r++)
    {
        for (int c = 0; c < 5; c++)
        {
            if (board[r][c] == -1)
            {
                winner = 1;
            }
        }
    }

    // Print the results
    if (winner)
    {
        printf("Congratulations! You won!\n");
    }
    else
    {
        printf("Sorry, you lost.\n");
    }

    return 0;
}