//Gemma-7B DATASET v1.0 Category: Matrix operations ; Style: real-life
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int a[2][2] = {{1, 2}, {3, 4}};
    int b[2][2] = {{5, 6}, {7, 8}};

    // Morpheus Operation
    int c[2][2] = {{a[0][0] + b[0][0], a[0][1] + b[0][1]},
        {a[1][0] + b[1][0], a[1][1] + b[1][1]}};

    // Trinity Operation
    int d[2][2] = {{a[0][0] - b[0][0], a[0][1] - b[0][1]},
        {a[1][0] - b[1][0], a[1][1] - b[1][1]}};

    // Neo Operation
    int e[2][2] = {{a[0][0] * b[0][0], a[0][1] * b[0][1]},
        {a[1][0] * b[1][0], a[1][1] * b[1][1]}};

    // Agent Smith Operation
    int f[2][2] = {{a[0][0] / b[0][0], a[0][1] / b[0][1]},
        {a[1][0] / b[1][0], a[1][1] / b[1][1]}};

    // Print the results
    for (int i = 0; i < 2; i++)
    {
        for (int j = 0; j < 2; j++)
        {
            printf("%d ", c[i][j]);
        }
        printf("\n");
    }

    for (int i = 0; i < 2; i++)
    {
        for (int j = 0; j < 2; j++)
        {
            printf("%d ", d[i][j]);
        }
        printf("\n");
    }

    for (int i = 0; i < 2; i++)
    {
        for (int j = 0; j < 2; j++)
        {
            printf("%d ", e[i][j]);
        }
        printf("\n");
    }

    for (int i = 0; i < 2; i++)
    {
        for (int j = 0; j < 2; j++)
        {
            printf("%d ", f[i][j]);
        }
        printf("\n");
    }

    return 0;
}