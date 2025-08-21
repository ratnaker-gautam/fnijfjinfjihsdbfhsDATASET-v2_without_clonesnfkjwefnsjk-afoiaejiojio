//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    time_t t = time(NULL);
    srand(t);

    // Create a surreal bingo card
    int card[5][5] = {{rand() % 10, rand() % 10, rand() % 10, rand() % 10, rand() % 10},
                           {rand() % 10, rand() % 10, rand() % 10, rand() % 10, rand() % 10},
                           {rand() % 10, rand() % 10, rand() % 10, rand() % 10, rand() % 10},
                           {rand() % 10, rand() % 10, rand() % 10, rand() % 10, rand() % 10},
                           {rand() % 10, rand() % 10, rand() % 10, rand() % 10, rand() % 10}};

    // Print the bingo card
    for (int i = 0; i < 5; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            printf("%d ", card[i][j]);
        }
        printf("\n");
    }

    // Generate the winning number
    int winNum = rand() % 10;

    // Check if the player has won
    for (int i = 0; i < 5; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            if (card[i][j] == winNum)
            {
                printf("You have won!");
                break;
            }
        }
    }

    // If the player has not won, print "Sorry"
    if (winNum != card[0][0] && winNum != card[1][0] && winNum != card[2][0] && winNum != card[3][0] && winNum != card[4][0])
    {
        printf("Sorry");
    }

    return 0;
}