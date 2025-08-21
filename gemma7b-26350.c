//Gemma-7B DATASET v1.0 Category: Procedurally Generated Maze ; Style: Romeo and Juliet
#include <stdlib.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 10

#define WALL 1
#define EMPTY 0

int main()
{
    int x, y, seed, map[WIDTH][HEIGHT];

    // Seed the random number generator
    seed = time(NULL);
    srand(seed);

    // Create the maze
    for (x = 0; x < WIDTH; x++)
    {
        for (y = 0; y < HEIGHT; y++)
        {
            map[x][y] = EMPTY;
        }
    }

    // Randomly generate walls
    for (x = 0; x < WIDTH; x++)
    {
        for (y = 0; y < HEIGHT; y++)
        {
            if (rand() % 20 == 0)
            {
                map[x][y] = WALL;
            }
        }
    }

    // Draw the maze
    for (x = 0; x < WIDTH; x++)
    {
        for (y = 0; y < HEIGHT; y++)
        {
            if (map[x][y] == WALL)
            {
                printf("#");
            }
            else
            {
                printf(".");
            }
        }
        printf("\n");
    }

    return 0;
}