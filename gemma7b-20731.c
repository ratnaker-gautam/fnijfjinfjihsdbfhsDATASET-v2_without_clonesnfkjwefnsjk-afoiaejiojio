//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: authentic
#include <stdio.h>
#include <stdlib.h>

#define MAX_NUM 20

int main()
{
    int i, j, k, num, bingo_card[MAX_NUM][MAX_NUM], win_card[MAX_NUM][MAX_NUM], flag = 0;

    // Generating Bingo Card
    for (i = 0; i < MAX_NUM; i++)
    {
        for (j = 0; j < MAX_NUM; j++)
        {
            bingo_card[i][j] = rand() % MAX_NUM + 1;
        }
    }

    // Generating Winning Card
    for (i = 0; i < MAX_NUM; i++)
    {
        for (j = 0; j < MAX_NUM; j++)
        {
            win_card[i][j] = rand() % MAX_NUM + 1;
        }
    }

    // Checking for Bingo
    while (!flag)
    {
        // Getting the number
        printf("Enter the number: ");
        scanf("%d", &num);

        // Checking if the number is on the winning card
        for (i = 0; i < MAX_NUM; i++)
        {
            for (j = 0; j < MAX_NUM; j++)
            {
                if (bingo_card[i][j] == num && win_card[i][j] == num)
                {
                    win_card[i][j] = 0;
                    flag = 1;
                }
            }
        }

        // If the number is not on the winning card, print an error message
        if (!flag)
        {
            printf("Error: The number is not on the winning card.\n");
        }
    }

    // Printing the winning card
    printf("Congratulations! You have won!\n");
    for (i = 0; i < MAX_NUM; i++)
    {
        for (j = 0; j < MAX_NUM; j++)
        {
            printf("%d ", win_card[i][j]);
        }
        printf("\n");
    }

    return 0;
}