//Gemma-7B DATASET v1.0 Category: QR code generator ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MODULE 2

int main()
{
    int n, d, i, j, x, y, center, radius;
    int matrix[MODULE][MODULE];

    // Generating random numbers for n and d
    n = rand() % 10 + 1;
    d = rand() % n + 1;

    // Creating a matrix
    for (i = 0; i < MODULE; i++)
    {
        for (j = 0; j < MODULE; j++)
        {
            matrix[i][j] = 0;
        }
    }

    // Placing the center of the QR code
    center = (MODULE - 1) / 2;
    radius = center - d;

    // Drawing the QR code
    for (x = center - radius; x <= center + radius; x++)
    {
        for (y = center - radius; y <= center + radius; y++)
        {
            if (x * x + y * y <= radius * radius)
            {
                matrix[x][y] = 1;
            }
        }
    }

    // Printing the QR code
    for (i = 0; i < MODULE; i++)
    {
        for (j = 0; j < MODULE; j++)
        {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }

    return 0;
}