//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: funny
#include <stdio.h>
#include <stdlib.h>

int main()
{
    system("clear");
    printf("Welcome to the C Bingo Simulator!\n");
    printf("Please select a number between 1 and 10: ");
    int num = rand() % 10 + 1;
    printf("Your number is: %d\n", num);

    // Create a 5x5 bingo card
    int bingoCard[25] = {0};
    for (int i = 0; i < 25; i++)
    {
        bingoCard[i] = rand() % 10 + 1;
    }

    // Check if the number is on the bingo card
    int found = 0;
    for (int i = 0; i < 25; i++)
    {
        if (bingoCard[i] == num)
        {
            bingoCard[i] = -1;
            found = 1;
        }
    }

    // Print the bingo card
    printf("Your bingo card:\n");
    for (int i = 0; i < 5; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            printf("%d ", bingoCard[i * 5 + j]);
        }
        printf("\n");
    }

    // Check if the number was found
    if (found)
    {
        printf("Congratulations! You won!\n");
    }
    else
    {
        printf("Sorry, you lose.\n");
    }

    return 0;
}