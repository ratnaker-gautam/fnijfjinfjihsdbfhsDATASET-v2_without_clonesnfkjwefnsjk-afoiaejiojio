//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: energetic
#include <stdio.h>
#include <stdlib.h>

void playBingo()
{
    system("clear");
    printf("Let's play Bingo!\n");

    // Create a 5x5 bingo card
    int card[25] = {0, 0, 0, 0, 0,
                         0, 0, 0, 0, 0,
                         0, 0, 0, 0, 0,
                         0, 0, 0, 0, 0,
                         0, 0, 0, 0, 0};

    // Generate the numbers for the balls
    int balls[25] = {1, 2, 3, 4, 5,
                         6, 7, 8, 9, 10,
                         11, 12, 13, 14, 15,
                         16, 17, 18, 19, 20,
                         21, 22, 23, 24, 25};

    // Draw the balls
    for (int i = 0; i < 25; i++)
    {
        int number = balls[i];
        printf("Number drawn: %d\n", number);

        // Mark the number on the card
        card[number - 1] = 1;

        // Check if the player has won
        if (checkBingo(card))
        {
            printf("Congratulations! You've won!\n");
            break;
        }
    }

    // Print the final card
    printCard(card);
}

int checkBingo(int *card)
{
    // Check the rows
    for (int i = 0; i < 5; i++)
    {
        if (card[i * 5] == 1 && card[i * 5 + 1] == 1 && card[i * 5 + 2] == 1 && card[i * 5 + 3] == 1 && card[i * 5 + 4] == 1)
        {
            return 1;
        }
    }

    // Check the columns
    for (int i = 0; i < 5; i++)
    {
        if (card[i] == 1 && card[i + 5] == 1 && card[i + 10] == 1 && card[i + 15] == 1 && card[i + 20] == 1)
        {
            return 1;
        }
    }

    // Check the diagonals
    if (card[0] == 1 && card[6] == 1 && card[12] == 1 && card[18] == 1 && card[24] == 1)
    {
        return 1;
    }

    return 0;
}

void printCard(int *card)
{
    printf("Your bingo card:\n");

    for (int i = 0; i < 5; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            printf("%d ", card[i * 5 + j]);
        }

        printf("\n");
    }
}

int main()
{
    playBingo();

    return 0;
}