//Gemma-7B DATASET v1.0 Category: Matrix operations ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int a[4][4] = {{1, 2, 3, 4},
                         {5, 6, 7, 8},
                         {9, 10, 11, 12},
                         {13, 14, 15, 16}};

    int r, c, i, j, k, l;

    printf("The case of the suspicious matrix...\n");

    printf("Here is the matrix:\n");
    for (r = 0; r < 4; r++)
    {
        for (c = 0; c < 4; c++)
        {
            printf("%d ", a[r][c]);
        }
        printf("\n");
    }

    printf("Now, let's perform some operations...\n");

    // Transpose the matrix
    for (i = 0; i < 4; i++)
    {
        for (j = 0; j < 4; j++)
        {
            k = a[i][j];
            a[i][j] = a[j][i];
            a[j][i] = k;
        }
    }

    printf("The transposed matrix is:\n");
    for (r = 0; r < 4; r++)
    {
        for (c = 0; c < 4; c++)
        {
            printf("%d ", a[r][c]);
        }
        printf("\n");
    }

    // Reverse each row of the matrix
    for (r = 0; r < 4; r++)
    {
        l = a[r][0];
        for (i = 0; i < 4; i++)
        {
            a[r][i] = a[r][i] ^ l;
        }
    }

    printf("The reversed matrix is:\n");
    for (r = 0; r < 4; r++)
    {
        for (c = 0; c < 4; c++)
        {
            printf("%d ", a[r][c]);
        }
        printf("\n");
    }

    printf("The mystery is solved!\n");
}