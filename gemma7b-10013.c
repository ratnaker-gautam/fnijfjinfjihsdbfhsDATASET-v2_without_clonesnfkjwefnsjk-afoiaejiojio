//Gemma-7B DATASET v1.0 Category: Procedural Space Adventure ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    char map[25][25] = {{0}};
    int x = 0, y = 0, health = 100, treasures = 0;
    char direction = 'f';

    for (int i = 0; i < 25; i++)
    {
        for (int j = 0; j < 25; j++)
        {
            map[i][j] = '-';
        }
    }

    map[x][y] = 'P';
    map[10][10] = 'T';

    srand(time(NULL));

    while (health > 0)
    {
        switch (direction)
        {
            case 'f':
                y++;
                break;
            case 'b':
                y--;
                break;
            case 'r':
                x++;
                break;
            case 'l':
                x--;
                break;
        }

        if (map[x][y] == 'S')
        {
            health -= 20;
            printf("You were slain by a treacherous space slug!\n");
            break;
        }
        else if (map[x][y] == 'T')
        {
            treasures++;
            map[x][y] = '-';
            printf("You found a treasure!\n");
        }
        else
        {
            map[x][y] = 'O';
            printf("You moved to a new location.\n");
        }

        system("clear");
        print_map(map);
        printf("Health: %d, Treasures: %d\n", health, treasures);
    }

    printf("Game Over!\n");
    return 0;
}

void print_map(char **map)
{
    for (int i = 0; i < 25; i++)
    {
        for (int j = 0; j < 25; j++)
        {
            printf("%c ", map[i][j]);
        }
        printf("\n");
    }
}