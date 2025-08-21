//Gemma-7B DATASET v1.0 Category: Weather simulation ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 20

int main()
{
    int x, y;
    char map[MAP_WIDTH][MAP_HEIGHT];

    // Initialize the map
    for (x = 0; x < MAP_WIDTH; x++)
    {
        for (y = 0; y < MAP_HEIGHT; y++)
        {
            map[x][y] = '-';
        }
    }

    // Create a storm
    map[10][10] = 'S';
    map[10][11] = 'S';
    map[11][10] = 'S';
    map[11][11] = 'S';

    // Simulate the wind
    time_t t;
    srand(time(NULL));
    for (t = 0; t < 1000; t++)
    {
        int dx = rand() % 3 - 1;
        int dy = rand() % 3 - 1;

        // Move the storm
        map[10 + dx][10 + dy] = 'S';
        map[10 - dx][10 - dy] = '-';
    }

    // Display the map
    for (x = 0; x < MAP_WIDTH; x++)
    {
        for (y = 0; y < MAP_HEIGHT; y++)
        {
            printf("%c ", map[x][y]);
        }
        printf("\n");
    }

    return 0;
}