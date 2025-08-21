//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 99
#define NUM_BINGO 5
#define CALL_NUM 10

int main()
{
    int i, j, k, num, bingo_card[NUM_BINGO][MAX_NUM], called_num[CALL_NUM];
    char win_msg[20] = "Congratulations! You won!";

    // Initialize the bingo card and called number arrays
    for (i = 0; i < NUM_BINGO; i++)
    {
        for (j = 0; j < MAX_NUM; j++)
        {
            bingo_card[i][j] = 0;
        }
    }

    for (k = 0; k < CALL_NUM; k++)
    {
        called_num[k] = 0;
    }

    // Generate the bingo numbers
    srand(time(NULL));
    for (i = 0; i < MAX_NUM; i++)
    {
        num = rand() % MAX_NUM + 1;
        if (bingo_card[0][num] == 0 && called_num[num] == 0)
        {
            bingo_card[0][num] = 1;
            called_num[num] = 1;
        }
    }

    // Check if the player has won
    for (i = 0; i < NUM_BINGO; i++)
    {
        for (j = 0; j < MAX_NUM; j++)
        {
            if (bingo_card[i][j] == 5)
            {
                printf("%s\n", win_msg);
                return 0;
            }
        }
    }

    // If the player has not won, display a message
    printf("Sorry, you have not won.\n");

    return 0;
}