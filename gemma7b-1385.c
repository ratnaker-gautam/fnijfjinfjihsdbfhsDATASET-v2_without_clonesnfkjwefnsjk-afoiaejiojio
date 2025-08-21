//Gemma-7B DATASET v1.0 Category: Procedurally Generated Maze ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20

#define WALL 0
#define EMPTY 1
#define PATH 2

int main()
{
    int x, y, i, j, seed, map[WIDTH][HEIGHT], direction = 1;
    char c;

    // Seed the random number generator
    seed = time(NULL);
    srand(seed);

    // Create the maze
    for (i = 0; i < WIDTH; i++)
    {
        for (j = 0; j < HEIGHT; j++)
        {
            map[i][j] = EMPTY;
        }
    }

    // Randomly place walls
    for (i = 0; i < 50; i++)
    {
        x = rand() % WIDTH;
        y = rand() % HEIGHT;
        map[x][y] = WALL;
    }

    // Create the path
    map[0][0] = PATH;
    map[0][1] = PATH;
    map[1][0] = PATH;
    map[1][1] = PATH;

    // Display the maze
    for (i = 0; i < WIDTH; i++)
    {
        for (j = 0; j < HEIGHT; j++)
        {
            switch (map[i][j])
            {
                case WALL:
                    printf("#");
                    break;
                case EMPTY:
                    printf(" ");
                    break;
                case PATH:
                    printf("%c", direction);
                    direction = (direction + 1) % 4;
                    break;
            }
        }
        printf("\n");
    }

    // Get the user's input
    c = getchar();

    // Print the solution
    for (i = 0; i < WIDTH; i++)
    {
        for (j = 0; j < HEIGHT; j++)
        {
            switch (map[i][j])
            {
                case WALL:
                    printf("#");
                    break;
                case EMPTY:
                    printf(" ");
                    break;
                case PATH:
                    printf(".");
                    break;
            }
        }
        printf("\n");
    }

    return 0;
}