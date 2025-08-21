//Falcon2-11B DATASET v1.0 Category: Bingo Simulator ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate a random number between 1 and 75
int getRandomNumber(void)
{
    return rand() % 75 + 1;
}

// Function to generate a random bingo card
void generateBingoCard(int card[5][5])
{
    for (int i = 0; i < 5; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            card[i][j] = getRandomNumber();
        }
    }
}

// Function to check if a bingo card has a winner
int isBingoWinner(int card[5][5])
{
    int count[5] = {0}; // Array to keep track of the number of times each number has been called
    int called[5] = {0}; // Array to keep track of the numbers that have been called

    for (int i = 0; i < 5; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            if (card[i][j] == 1)
            {
                count[card[i][j] - 1]++; // Increment the count for the current number
            }
            if (card[i][j] == 75)
            {
                called[0] = 1; // Mark that the number 75 has been called
            }
        }
    }

    // Check if any row or column has 5 marks
    for (int i = 0; i < 5; i++)
    {
        if (count[i] == 5)
        {
            return 1; // Return 1 if a row or column has 5 marks
        }
    }

    // Check if the diagonal has 5 marks
    for (int i = 0; i < 4; i++)
    {
        if (count[i] == 5)
        {
            return 1; // Return 1 if the diagonal has 5 marks
        }
    }

    // Check if the other diagonal has 5 marks
    for (int i = 0; i < 4; i++)
    {
        if (count[i] == 5)
        {
            return 1; // Return 1 if the other diagonal has 5 marks
        }
    }

    return 0; // Return 0 if there is no winner
}

int main(void)
{
    int card[5][5]; // Array to store the bingo card
    int winner = 0; // Variable to keep track of the winner

    srand(time(NULL)); // Seed the random number generator

    generateBingoCard(card); // Generate a random bingo card

    printf("Bingo Card:\n");
    for (int i = 0; i < 5; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            printf("%d ", card[i][j]);
        }
        printf("\n");
    }

    while (winner == 0)
    {
        printf("Calling a number...\n");
        int number = getRandomNumber(); // Generate a random number between 1 and 75
        printf("Called number: %d\n", number);
        for (int i = 0; i < 5; i++)
        {
            for (int j = 0; j < 5; j++)
            {
                if (card[i][j] == number)
                {
                    card[i][j] = 0; // Mark the number as called
                }
            }
        }
        if (isBingoWinner(card))
        {
            winner = 1; // Set the winner flag if there is a winner
        }
    }

    printf("Congratulations, you are the winner!\n");
    return 0;
}