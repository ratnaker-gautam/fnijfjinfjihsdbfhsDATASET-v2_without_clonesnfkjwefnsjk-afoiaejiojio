//Gemma-7B DATASET v1.0 Category: Table Game ; Style: scientific
#include <stdio.h>
#include <stdlib.h>

int main()
{
    // Define a table of integers
    int table[6][6] = {{0, 1, 2, 3, 4, 5},
                           {6, 7, 8, 9, 10, 11},
                           {12, 13, 14, 15, 16, 17},
                           {18, 19, 20, 21, 22, 23},
                           {24, 25, 26, 27, 28, 29},
                           {30, 31, 32, 33, 34, 35}};

    // Print the table
    for (int r = 0; r < 6; r++)
    {
        for (int c = 0; c < 6; c++)
        {
            printf("%d ", table[r][c]);
        }
        printf("\n");
    }

    // Calculate the sum of each row
    int rowSum[6] = {0};
    for (int r = 0; r < 6; r++)
    {
        for (int c = 0; c < 6; c++)
        {
            rowSum[r] += table[r][c];
        }
    }

    // Print the row sums
    printf("The row sums are:");
    for (int i = 0; i < 6; i++)
    {
        printf(" %d ", rowSum[i]);
    }
    printf("\n");

    // Calculate the sum of each column
    int columnSum[6] = {0};
    for (int r = 0; r < 6; r++)
    {
        for (int c = 0; c < 6; c++)
        {
            columnSum[c] += table[r][c];
        }
    }

    // Print the column sums
    printf("The column sums are:");
    for (int i = 0; i < 6; i++)
    {
        printf(" %d ", columnSum[i]);
    }
    printf("\n");

    return 0;
}