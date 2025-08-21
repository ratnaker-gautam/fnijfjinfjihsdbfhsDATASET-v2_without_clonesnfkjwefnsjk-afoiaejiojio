//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>

int main()
{
    // Declare a 5x5 Bingo card
    int bingoCard[5][5] = {{0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0}};

    // Generate a list of numbers from 1 to 25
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
    int drawnNumbers[10] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};

    // Play the game
    int round = 0;
    while (!won(bingoCard, drawnNumbers) && round < 10)
    {
        // Draw a number
        int number = numbers[rand() % 25];

        // Check if the number has already been drawn
        if (drawnNumbers[number] == 0)
        {
            // Mark the number as drawn
            drawnNumbers[number] = 1;

            // Check if the player has won
            if (won(bingoCard, drawnNumbers))
            {
                // The player has won!
                printf("Congratulations! You have won!\n");
            }
            else
            {
                // The player has not won, so move on to the next round
                round++;
            }
        }
    }

    // The game is over, so print the final score
    printf("Your final score is: %d\n", round);

    return 0;
}

int won(int **bingoCard, int *drawnNumbers)
{
    // Check if the player has won in a row
    for (int i = 0; i < 5; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            if (bingoCard[i][j] == 0 && drawnNumbers[bingoCard[i][j]] == 1)
            {
                return 1;
            }
        }
    }

    // Check if the player has won in a column
    for (int i = 0; i < 5; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            if (bingoCard[j][i] == 0 && drawnNumbers[bingoCard[j][i]] == 1)
            {
                return 1;
            }
        }
    }

    // Check if the player has won in a diagonal
    if (bingoCard[0][0] == 0 && drawnNumbers[bingoCard[0][0]] == 1 &&
        bingoCard[2][2] == 0 && drawnNumbers[bingoCard[2][2]] == 1)
    {
        return 1;
    }

    // The player has not won
    return 0;
}