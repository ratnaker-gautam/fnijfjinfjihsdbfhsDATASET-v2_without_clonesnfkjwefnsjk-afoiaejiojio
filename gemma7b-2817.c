//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>

#define MAX_NUM 25

int main()
{
    // Define a 5x5 Bingo Card
    int bingoCard[5][5] = {{0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0}};

    // Initialize the Bingo Ball
    int bingoBall[MAX_NUM] = {0, 1, 2, 3, 4,
                              5, 6, 7, 8, 9,
                              10, 11, 12, 13, 14,
                              15, 16, 17, 18, 19,
                              20, 21, 22, 23, 24};

    // Draw the Bingo Ball
    int drawNumber = rand() % MAX_NUM;
    bingoBall[drawNumber] = 1;

    // Check if the Bingo Card has been completed
    int isBingo = 0;
    for (int i = 0; i < 5; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            if (bingoCard[i][j] == bingoBall[drawNumber] && bingoCard[i][j] != 0)
            {
                bingoCard[i][j] = 2;
            }
        }
    }

    // Print the Bingo Card
    for (int i = 0; i < 5; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            printf("%d ", bingoCard[i][j]);
        }
        printf("\n");
    }

    // Check if the Bingo Card has been completed
    if (bingoCard[0][0] == 2 && bingoCard[0][1] == 2 && bingoCard[0][2] == 2 && bingoCard[0][3] == 2 && bingoCard[0][4] == 2)
    {
        printf("Bingo!\n");
    }

    return 0;
}