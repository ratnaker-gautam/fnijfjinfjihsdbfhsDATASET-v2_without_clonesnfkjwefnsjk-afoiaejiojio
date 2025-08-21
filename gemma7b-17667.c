//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void main()
{
    system("clear");
    srand(time(NULL));

    // Define Bingo Card
    int bingoCard[5][5] = {{0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0}};

    // Generate Bingo Numbers
    int numbers[24] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10,
                        11, 12, 13, 14, 15, 16,
                        17, 18, 19, 20, 21, 22, 23, 24};

    // Shuffle Bingo Numbers
    shuffle(numbers, 24);

    // Mark Numbers on Bingo Card
    for (int i = 0; i < 24; i++)
    {
        int number = numbers[i];
        for (int j = 0; j < 5; j++)
        {
            for (int k = 0; k < 5; k++)
            {
                if (bingoCard[j][k] == number)
                {
                    bingoCard[j][k] = -1;
                }
            }
        }
    }

    // Check if Bingo
    int bingo = 0;
    for (int i = 0; i < 5; i++)
    {
        if (bingoCard[i][0] == -1 && bingoCard[i][1] == -1 && bingoCard[i][2] == -1 && bingoCard[i][3] == -1 && bingoCard[i][4] == -1)
        {
            bingo = 1;
        }
    }

    // Print Bingo Result
    if (bingo)
    {
        printf("Congratulations! You have won!\n");
    }
    else
    {
        printf("Sorry, you have not won.\n");
    }

    return 0;
}

void shuffle(int *arr, int n)
{
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = i + 1; j < n; j++)
        {
            int tmp = arr[i];
            arr[i] = arr[j];
            arr[j] = tmp;
        }
    }
}