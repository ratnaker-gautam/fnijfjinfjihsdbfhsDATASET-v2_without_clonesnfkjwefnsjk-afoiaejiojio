//Gemma-7B DATASET v1.0 Category: Game ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>

void serene_river(int);

int main()
{
    serene_river(5);
    return 0;
}

void serene_river(int n)
{
    int i, j, water_level = n, stones_placed = 0;
    char river[n][n];

    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
        {
            river[i][j] = '-';
        }
    }

    river[0][0] = 'W';

    for (i = 0; stones_placed < 10; i++)
    {
        int x = rand() % n;
        int y = rand() % n;

        if (river[x][y] == '-')
        {
            river[x][y] = 'S';
            stones_placed++;
        }
    }

    printf("Serene River\n");

    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
        {
            printf("%c ", river[i][j]);
        }
        printf("\n");
    }

    printf("Number of Stones Placed: %d\n", stones_placed);
}