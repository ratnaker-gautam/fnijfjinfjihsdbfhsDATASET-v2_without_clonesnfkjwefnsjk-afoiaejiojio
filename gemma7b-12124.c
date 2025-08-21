//Gemma-7B DATASET v1.0 Category: Game ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>

int main()
{
    char map[20][20] = {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}};

    map[10][10] = 1;
    map[11][10] = 1;
    map[10][11] = 1;
    map[11][11] = 1;

    int x = 0, y = 0;
    int direction = 0;

    while (1)
    {
        system("cls");
        draw_map(map);

        switch (direction)
        {
            case 0:
                x--;
                break;
            case 1:
                y++;
                break;
            case 2:
                x++;
                break;
            case 3:
                y--;
                break;
        }

        if (map[x][y] == 1)
        {
            printf("You found it!\n");
            break;
        }
        else if (x < 0 || y < 0)
        {
            printf("You have reached the edge of the map.\n");
            break;
        }

        sleep(1);
    }

    return 0;
}

void draw_map(char **map)
{
    for (int i = 0; i < 20; i++)
    {
        for (int j = 0; j < 20; j++)
        {
            printf("%c ", map[i][j]);
        }

        printf("\n");
    }
}