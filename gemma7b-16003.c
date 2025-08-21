//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: safe
#include <stdio.h>
#include <stdlib.h>

int main()
{
    // Define a 5x5 bingo card
    int board[5][5] = {{0, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0}};

    // Initialize the bingo numbers
    int numbers[25] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10,
                           11, 12, 13, 14, 15, 16,
                           17, 18, 19, 20, 21, 22,
                           23, 24, 25};

    // Shuffle the numbers
    srand(time(NULL));
    for (int i = 0; i < 25; i++)
    {
        int index = rand() % 25;
        int temp = numbers[i];
        numbers[i] = numbers[index];
        numbers[index] = temp;
    }

    // Draw the numbers
    for (int i = 0; i < 25; i++)
    {
        int number = numbers[i];

        // Check if the number has been called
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

        // Print the number
        printf("%d ", number);
    }

    // Check if anyone has won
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

    // Print the winner
    if (winner)
    {
        printf("Winner!");
    }

    return 0;
}