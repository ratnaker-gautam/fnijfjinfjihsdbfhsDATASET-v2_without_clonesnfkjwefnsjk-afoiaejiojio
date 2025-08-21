//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM_ROWS 5
#define MAX_NUM_COLS 5

int main()
{
    // Seed the random number generator
    srand(time(NULL));

    // Create the bingo card
    int bingoCard[MAX_NUM_ROWS][MAX_NUM_COLS] = {{0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0}};

    // Fill the bingo card with random numbers
    for (int i = 0; i < MAX_NUM_ROWS; i++)
    {
        for (int j = 0; j < MAX_NUM_COLS; j++)
        {
            bingoCard[i][j] = rand() % 90 + 1;
        }
    }

    // Print the bingo card
    printf("Your Bingo Card:\n");
    for (int i = 0; i < MAX_NUM_ROWS; i++)
    {
        for (int j = 0; j < MAX_NUM_COLS; j++)
        {
            printf("%d ", bingoCard[i][j]);
        }
        printf("\n");
    }

    // Draw the winning numbers
    int winningNumbers[MAX_NUM_ROWS * MAX_NUM_COLS] = {0, 0, 0, 0, 0,
    0, 0, 0, 0, 0,
    0, 0, 0, 0, 0,
    0, 0, 0, 0, 0,
    0, 0, 0, 0, 0};

    // Fill the winning numbers with random numbers
    for (int i = 0; i < MAX_NUM_ROWS * MAX_NUM_COLS; i++)
    {
        winningNumbers[i] = rand() % 90 + 1;
    }

    // Print the winning numbers
    printf("The Winning Numbers are:\n");
    for (int i = 0; i < MAX_NUM_ROWS * MAX_NUM_COLS; i++)
    {
        printf("%d ", winningNumbers[i]);
    }

    // Check if the player has won
    int hasWon = 0;
    for (int i = 0; i < MAX_NUM_ROWS; i++)
    {
        for (int j = 0; j < MAX_NUM_COLS; j++)
        {
            if (bingoCard[i][j] == winningNumbers[j])
            {
                hasWon = 1;
            }
        }
    }

    // Print the winner's message
    if (hasWon)
    {
        printf("Congratulations! You have won!");
    }
    else
    {
        printf("Sorry, you have not won.");
    }

    return 0;
}