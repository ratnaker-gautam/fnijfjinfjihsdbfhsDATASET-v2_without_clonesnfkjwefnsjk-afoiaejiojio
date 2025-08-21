//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 5
#define COLS 5
#define NUM_BALLS 75

int main()
{
    int bingo_card[ROWS][COLS];
    int ball_num;
    char ball_letter;
    int i, j, k;
    int bingo_won = 0;

    // Initialize the bingo card with random numbers
    srand(time(NULL));
    for (i = 0; i < ROWS; i++)
    {
        for (j = 0; j < COLS; j++)
        {
            bingo_card[i][j] = rand() % NUM_BALLS + 1;
        }
    }

    // Print the bingo card
    printf("Bingo Card:\n");
    for (i = 0; i < ROWS; i++)
    {
        for (j = 0; j < COLS; j++)
        {
            printf("%d ", bingo_card[i][j]);
        }
        printf("\n");
    }

    // Generate and call out the bingo balls
    for (k = 1; k <= NUM_BALLS; k++)
    {
        ball_num = rand() % NUM_BALLS + 1;
        ball_letter = 'B' + k - 1;
        printf("%c%d ", ball_letter, ball_num);

        // Check if the ball matches any number on the bingo card
        for (i = 0; i < ROWS; i++)
        {
            for (j = 0; j < COLS; j++)
            {
                if (bingo_card[i][j] == ball_num)
                {
                    bingo_card[i][j] = 0;
                }
            }
        }

        // Check if the player has won bingo
        for (i = 0; i < ROWS; i++)
        {
            if (bingo_card[i][0] == 0 && bingo_card[i][1] == 0 && bingo_card[i][2] == 0 && bingo_card[i][3] == 0 && bingo_card[i][4] == 0)
            {
                printf("Bingo! Player %d wins!\n", i + 1);
                bingo_won = 1;
                break;
            }
        }

        if (bingo_won)
        {
            break;
        }
    }

    return 0;
}