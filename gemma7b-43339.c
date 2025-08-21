//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: introspective
#include <stdio.h>
#include <stdlib.h>

void main()
{
    // Create a 5x5 bingo card
    int board[25] = {0};
    for(int i = 0; i < 25; i++)
    {
        board[i] = rand() % 9 + 1;
    }

    // Print the bingo card
    printf("   BINGO CARD:\n");
    for(int r = 0; r < 5; r++)
    {
        for(int c = 0; c < 5; c++)
        {
            printf("%d ", board[r * 5 + c]);
        }
        printf("\n");
    }

    // Draw numbers
    int drawn_numbers[10] = {0};
    for(int i = 0; i < 10; i++)
    {
        drawn_numbers[i] = rand() % 9 + 1;
    }

    // Check for bingo
    int bingo = 0;
    for(int i = 0; i < 25; i++)
    {
        for(int j = 0; j < 10; j++)
        {
            if(board[i] == drawn_numbers[j])
            {
                board[i] = -1;
            }
        }
        if(board[i] == -1)
        {
            bingo = 1;
        }
    }

    // Print the winning numbers
    if(bingo)
    {
        printf("YOU WIN!\n");
        for(int i = 0; i < 10; i++)
        {
            printf("%d ", drawn_numbers[i]);
        }
    }
    else
    {
        printf("Sorry, you lose.\n");
    }

    return 0;
}