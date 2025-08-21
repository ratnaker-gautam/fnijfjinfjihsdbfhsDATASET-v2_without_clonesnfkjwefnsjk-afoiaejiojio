//Falcon-180B DATASET v1.0 Category: Pattern printing ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    int i, j, n, m, k;
    int x, y, a, b, c, d, e, f;
    int g, h, u, v, o, r, t, s;
    int hearts[10][10];
    int roses[10][10];
    int chocolates[10][10];

    // Initialize the matrices
    for (i = 0; i < 10; i++)
    {
        for (j = 0; j < 10; j++)
        {
            hearts[i][j] = 0;
            roses[i][j] = 0;
            chocolates[i][j] = 0;
        }
    }

    // Take input from the user
    printf("Enter the size of the matrix: ");
    scanf("%d", &n);

    printf("Enter the number of hearts: ");
    scanf("%d", &m);

    printf("Enter the number of roses: ");
    scanf("%d", &k);

    // Fill the matrices
    for (i = 0; i < m; i++)
    {
        x = rand() % n;
        y = rand() % n;
        while (hearts[x][y] == 1)
        {
            x = rand() % n;
            y = rand() % n;
        }
        hearts[x][y] = 1;
    }

    for (i = 0; i < k; i++)
    {
        x = rand() % n;
        y = rand() % n;
        while (roses[x][y] == 1)
        {
            x = rand() % n;
            y = rand() % n;
        }
        roses[x][y] = 1;
    }

    // Print the matrices
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
        {
            if (hearts[i][j] == 1)
            {
                printf("@");
            }
            else if (roses[i][j] == 1)
            {
                printf("*");
            }
            else if (chocolates[i][j] == 1)
            {
                printf("$");
            }
            else
            {
                printf(" ");
            }
        }
        printf("\n");
    }

    return 0;
}