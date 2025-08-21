//Gemma-7B DATASET v1.0 Category: Procedurally Generated Maze ; Style: post-apocalyptic
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 50

#define EMPTY 0
#define WALL 1
#define PATH 2

int main()
{
    int x, y, i, j, seed, map[WIDTH][HEIGHT];

    // Seed the random number generator
    seed = time(NULL);
    srand(seed);

    // Create the map
    for (x = 0; x < WIDTH; x++)
    {
        for (y = 0; y < HEIGHT; y++)
        {
            map[x][y] = EMPTY;
        }
    }

    // Generate the walls
    for (i = 0; i < 10; i++)
    {
        x = rand() % WIDTH;
        y = rand() % HEIGHT;
        map[x][y] = WALL;
    }

    // Generate the path
    for (i = 0; i < 5; i++)
    {
        x = rand() % WIDTH;
        y = rand() % HEIGHT;
        map[x][y] = PATH;
    }

    // Print the map
    for (x = 0; x < WIDTH; x++)
    {
        for (y = 0; y < HEIGHT; y++)
        {
            switch (map[x][y])
            {
                case EMPTY:
                    printf(" ");
                    break;
                case WALL:
                    printf("#");
                    break;
                case PATH:
                    printf("o");
                    break;
            }
        }
        printf("\n");
    }

    return 0;
}