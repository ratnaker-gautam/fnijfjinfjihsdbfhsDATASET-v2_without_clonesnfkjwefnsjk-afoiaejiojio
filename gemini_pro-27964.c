//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: minimalist
#include <stdlib.h>
#include <stdio.h>

#define UNVISITED -1
#define DEAD_END 0

int maze[10][10];

void print_maze()
{
    for (int i = 0; i < 10; i++)
    {
        for (int j = 0; j < 10; j++)
        {
            if (maze[i][j] == UNVISITED)
                printf("#");
            else if (maze[i][j] == DEAD_END)
                printf(".");
            else
                printf(" ");
        }
        printf("\n");
    }
}

void generate_maze()
{
    int i, j, x, y, direction;
    for (i = 0; i < 10; i++)
        for (j = 0; j < 10; j++)
            maze[i][j] = UNVISITED;

    x = 0;
    y = 0;
    direction = 0;
    while (1)
    {
        if (maze[x][y] == UNVISITED)
        {
            maze[x][y] = 0;
            switch (direction)
            {
            case 0: // north
                if (x > 0 && maze[x - 1][y] == UNVISITED)
                {
                    x--;
                    direction = 0;
                }
                else if (y > 0 && maze[x][y - 1] == UNVISITED)
                {
                    y--;
                    direction = 1;
                }
                else
                    direction = 2;
                break;
            case 1: // west
                if (y > 0 && maze[x][y - 1] == UNVISITED)
                {
                    y--;
                    direction = 1;
                }
                else if (x > 0 && maze[x - 1][y] == UNVISITED)
                {
                    x--;
                    direction = 0;
                }
                else
                    direction = 2;
                break;
            case 2: // south
                if (x < 9 && maze[x + 1][y] == UNVISITED)
                {
                    x++;
                    direction = 2;
                }
                else if (y < 9 && maze[x][y + 1] == UNVISITED)
                {
                    y++;
                    direction = 3;
                }
                else
                    direction = 0;
                break;
            case 3: // east
                if (y < 9 && maze[x][y + 1] == UNVISITED)
                {
                    y++;
                    direction = 3;
                }
                else if (x < 9 && maze[x + 1][y] == UNVISITED)
                {
                    x++;
                    direction = 2;
                }
                else
                    direction = 0;
                break;
            }
        }
        else
        {
            if (direction == 0)
                x++;
            else if (direction == 1)
                y++;
            else if (direction == 2)
                x--;
            else if (direction == 3)
                y--;
            if (x < 0 || x > 9 || y < 0 || y > 9)
            {
                break;
            }
            if (maze[x][y] == DEAD_END)
            {
                continue;
            }
            else
            {
                maze[x][y] = DEAD_END;
                direction = (direction + 2) % 4;
            }
        }
    }
}

int main(void)
{
    generate_maze();
    print_maze();
    return 0;
}