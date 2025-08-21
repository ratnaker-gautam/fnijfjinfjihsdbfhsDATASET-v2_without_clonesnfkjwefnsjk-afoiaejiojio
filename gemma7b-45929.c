//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 10
#define MAX_ROUNDS 5

int main()
{
    // Seed the random number generator
    srand(time(NULL));

    // Create a bingo card
    int bingoCard[MAX_NUM] = {0};

    // Populate the bingo card
    PopulateBingoCard(bingoCard);

    // Play the bingo game
    PlayBingo(bingoCard);

    return 0;
}

void PopulateBingoCard(int *bingoCard)
{
    for (int i = 0; i < MAX_NUM; i++)
    {
        bingoCard[i] = rand() % MAX_NUM + 1;
    }
}

void PlayBingo(int *bingoCard)
{
    // Draw the numbers
    for (int round = 0; round < MAX_ROUNDS; round++)
    {
        int numberDrawn = DrawNumber();

        // Check if the number is on the bingo card
        if (Bingo(bingoCard, numberDrawn))
        {
            // The player has won!
            printf("Congratulations! You have won!");
            break;
        }
    }

    // The player has not won.
    printf("Sorry, you have not won.");
}

int DrawNumber()
{
    return rand() % MAX_NUM + 1;
}

int Bingo(int *bingoCard, int numberDrawn)
{
    for (int i = 0; i < MAX_NUM; i++)
    {
        if (bingoCard[i] == numberDrawn)
        {
            return 1;
        }
    }

    return 0;
}