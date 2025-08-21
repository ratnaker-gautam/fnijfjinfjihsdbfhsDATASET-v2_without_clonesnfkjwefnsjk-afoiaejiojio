//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    // Define a 5x5 grid of numbers
    int numbers[25] = {
        1, 2, 3, 4, 5,
        6, 7, 8, 9, 10,
        11, 12, 13, 14, 15,
        16, 17, 18, 19, 20,
        21, 22, 23, 24, 25
    };

    // Shuffle the numbers
    srand(time(NULL));
    for (int i = 0; i < 25; i++)
    {
        int randomIndex = rand() % 25;
        int temp = numbers[i];
        numbers[i] = numbers[randomIndex];
        numbers[randomIndex] = temp;
    }

    // Create a bingo card
    int bingoCard[5][5] = {{0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0}};

    // Fill the bingo card with random numbers from the grid
    for (int i = 0; i < 25; i++)
    {
        int number = numbers[i];
        for (int r = 0; r < 5; r++)
        {
            for (int c = 0; c < 5; c++)
            {
                if (bingoCard[r][c] == 0 && number == bingoCard[r][c])
                {
                    bingoCard[r][c] = 1;
                }
            }
        }
    }

    // Check if the player has won
    int winner = 0;
    for (int r = 0; r < 5; r++)
    {
        // Check if the row has won
        if (bingoCard[r][0] && bingoCard[r][1] && bingoCard[r][2] && bingoCard[r][3] && bingoCard[r][4] == 1)
        {
            winner = 1;
        }

        // Check if the column has won
        for (int c = 0; c < 5; c++)
        {
            if (bingoCard[0][c] && bingoCard[1][c] && bingoCard[2][c] && bingoCard[3][c] && bingoCard[4][c] == 1)
            {
                winner = 1;
            }
        }

        // Check if the diagonal has won
        if (bingoCard[0][0] && bingoCard[1][1] && bingoCard[2][2] && bingoCard[3][3] && bingoCard[4][4] == 1)
        {
            winner = 1;
        }
    }

    // Print the results
    if (winner)
    {
        printf("Congratulations! You have won!");
    }
    else
    {
        printf("Sorry, you have not won.");
    }

    return 0;
}