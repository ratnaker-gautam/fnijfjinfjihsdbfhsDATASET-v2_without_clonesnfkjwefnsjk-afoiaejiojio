//Gemma-7B DATASET v1.0 Category: Maze Route Finder ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 10

int main()
{
    int maze[MAX_SIZE][MAX_SIZE] = {{0, 0, 1, 0, 0, 0, 0, 1, 0, 0},
                                 {0, 1, 1, 0, 0, 0, 0, 1, 0, 0},
                                 {1, 0, 0, 1, 0, 0, 0, 0, 0, 0},
                                 {0, 0, 1, 0, 0, 0, 0, 0, 0, 0},
                                 {0, 0, 0, 0, 1, 0, 0, 0, 0, 0},
                                 {0, 0, 0, 0, 0, 1, 0, 0, 0, 0},
                                 {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                                 {1, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                                 {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                                 {0, 0, 0, 0, 0, 0, 0, 0, 0, 1}};

    int x = 0, y = 0, direction = 0;

    char direction_arr[] = {'U', 'R', 'D', 'L'};

    while (maze[x][y] != 1)
    {
        switch (direction)
        {
            case 0:
                y++;
                break;
            case 1:
                x++;
                break;
            case 2:
                y--;
                break;
            case 3:
                x--;
                break;
        }

        if (maze[x][y] == 0)
        {
            maze[x][y] = 2;
        }
    }

    printf("The path: ");

    for (x = 0; x < MAX_SIZE; x++)
    {
        for (y = 0; y < MAX_SIZE; y++)
        {
            if (maze[x][y] == 2)
            {
                printf("%c ", direction_arr[direction]);
            }
        }
    }

    printf("\n");

    return 0;
}