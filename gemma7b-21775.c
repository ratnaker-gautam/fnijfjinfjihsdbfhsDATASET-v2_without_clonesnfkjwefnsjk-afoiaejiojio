//Gemma-7B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 20

int main()
{
    // Seed the random number generator
    srand(time(NULL));

    // Generate the map
    int **map = generate_map();

    // Traverse the map
    traverse_map(map);

    // Destroy the map
    destroy_map(map);

    return 0;
}

int generate_map()
{
    int **map = malloc(MAP_WIDTH * MAP_HEIGHT * sizeof(int));

    // Populate the map with random numbers
    for (int x = 0; x < MAP_WIDTH; x++)
    {
        for (int y = 0; y < MAP_HEIGHT; y++)
        {
            map[x][y] = rand() % 10;
        }
    }

    return map;
}

void traverse_map(int **map)
{
    // Move through the map
    for (int x = 0; x < MAP_WIDTH; x++)
    {
        for (int y = 0; y < MAP_HEIGHT; y++)
        {
            // Check if the cell is safe
            if (map[x][y] < 5)
            {
                // Print the cell
                printf("(%d, %d): %d\n", x, y, map[x][y]);
            }
        }
    }
}

void destroy_map(int **map)
{
    // Free the memory allocated for the map
    free(map);
}