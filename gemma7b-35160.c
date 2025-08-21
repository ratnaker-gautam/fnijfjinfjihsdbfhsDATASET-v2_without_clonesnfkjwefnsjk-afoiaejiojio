//Gemma-7B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>

#define MAP_SIZE 20

int main()
{
    // Procedurally generate the map
    int **map = generate_map(MAP_SIZE);

    // Explore the map
    explore_map(map);

    // Free the memory
    free(map);

    return 0;
}

int generate_map(int size)
{
    int **map = malloc(size * size * sizeof(int));
    for (int y = 0; y < size; y++)
    {
        for (int x = 0; x < size; x++)
        {
            map[y][x] = rand() % 3;
        }
    }
    return map;
}

void explore_map(int **map)
{
    int x = 0, y = 0;
    map[y][x] = 1;
    while (map[y][x] != -1)
    {
        int direction = rand() % 4;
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
        map[y][x] = 1;
    }
}