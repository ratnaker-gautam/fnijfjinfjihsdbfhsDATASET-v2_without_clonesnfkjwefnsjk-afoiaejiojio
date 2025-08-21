//Gemma-7B DATASET v1.0 Category: Procedural Space Adventure ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    int n, m, x, y, z, i, j, k, l, r, b, a, r_x, r_y, r_z;
    char ch, map[1000], character;

    srand(time(NULL));

    n = rand() % 10 + 1;
    m = rand() % n + 1;

    map[0] = 'M';
    for (i = 1; i < n; i++)
    {
        map[i] = '#';
    }

    character = 'A' + rand() % 26;

    x = rand() % m;
    y = rand() % m;
    z = rand() % m;

    r_x = rand() % m;
    r_y = rand() % m;
    r_z = rand() % m;

    for (i = 0; i < n; i++)
    {
        for (j = 0; j < m; j++)
        {
            if (map[i * m + j] == '#')
            {
                map[i * m + j] = character;
            }
        }
    }

    map[r_x * m + r_y] = 'X';

    for (i = 0; i < n; i++)
    {
        for (j = 0; j < m; j++)
        {
            printf("%c ", map[i * m + j]);
        }
        printf("\n");
    }

    printf("Character: %c\n", character);

    printf("Position: (%d, %d, %d)\n", x, y, z);

    printf("Target Position: (%d, %d, %d)\n", r_x, r_y, r_z);

    return 0;
}