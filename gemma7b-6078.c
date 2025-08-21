//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BALLS 10
#define MAX_ROWS 5
#define MAX_COLS 5

int main()
{
    // Seed random number generator
    srand(time(NULL));

    // Create a bingo card
    int bingoCard[MAX_ROWS][MAX_COLS] = {{0, 0, 0, 0, 0},
                                 {0, 0, 0, 0, 0},
                                 {0, 0, 0, 0, 0},
                                 {0, 0, 0, 0, 0},
                                 {0, 0, 0, 0, 0}};

    // Create balls
    int balls[MAX_BALLS] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

    // Draw balls
    for (int i = 0; i < MAX_BALLS; i++)
    {
        // Randomly select a ball
        int ballNumber = balls[rand() % MAX_BALLS];

        // Mark the ball on the card
        bingoCard[rand() % MAX_ROWS][rand() % MAX_COLS] = ballNumber;
    }

    // Check for bingo
    int bingo = 0;
    for (int r = 0; r < MAX_ROWS; r++)
    {
        for (int c = 0; c < MAX_COLS; c++)
        {
            // If the cell is not empty and it is the same as the first cell
            if (bingoCard[r][c] != 0 && bingoCard[r][c] == bingoCard[0][0])
            {
                bingo = 1;
            }
        }
    }

    // Print the results
    if (bingo)
    {
        printf("Bingo!\n");
    }
    else
    {
        printf("No bingo.\n");
    }

    return 0;
}