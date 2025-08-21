//Gemma-7B DATASET v1.0 Category: Percolation Simulator ; Style: rigorous
#include <stdlib.h>
#include <stdio.h>

#define MAX_SIZE 256

int main()
{
    int **arr;
    int i, j, size, iterations = 0;
    char command;

    printf("Enter the size of the grid (recommended: 256): ");
    scanf("%d", &size);

    arr = (int *)malloc(size * size * sizeof(int));
    for (i = 0; i < size; i++)
    {
        for (j = 0; j < size; j++)
        {
            arr[i][j] = 0;
        }
    }

    printf("Enter the number of iterations (recommended: 1000): ");
    scanf("%d", &iterations);

    for (iterations; iterations > 0; iterations--)
    {
        printf("Enter the command (S/F): ");
        scanf(" %c", &command);

        switch (command)
        {
            case 'S':
                printf("Enter the row and column of the seed (e.g. 10 10): ");
                scanf("%d %d", &i, &j);
                arr[i][j] = 1;
                break;
            case 'F':
                printf("Enter the row and column of the flood (e.g. 10 10): ");
                scanf("%d %d", &i, &j);
                flood(arr, size, i, j);
                break;
            default:
                printf("Invalid command.\n");
        }
    }

    return 0;
}

void flood(int **arr, int size, int x, int y)
{
    int i, j;

    if (arr[x][y] == 0)
    {
        arr[x][y] = 1;

        if (x > 0)
            flood(arr, size, x - 1, y);
        if (x < size - 1)
            flood(arr, size, x + 1, y);
        if (y > 0)
            flood(arr, size, x, y - 1);
        if (y < size - 1)
            flood(arr, size, x, y + 1);
    }
}