//Gemma-7B DATASET v1.0 Category: Robot movement control ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10

void draw_grid(int **grid, int r, int c)
{
    int i, j;
    for(i = 0; i < r; i++)
    {
        for(j = 0; j < c; j++)
        {
            printf("%c ", grid[i][j] ? '#' : '.');
        }
        printf("\n");
    }
}

int main()
{
    int **grid = NULL;
    int r, c, i, j, direction = 0, speed = 1, x_change = 0, y_change = 0;

    printf("Enter the number of rows: ");
    scanf("%d", &r);

    printf("Enter the number of columns: ");
    scanf("%d", &c);

    grid = (int**)malloc(r * sizeof(int*) + c * sizeof(int));
    for(i = 0; i < r; i++)
    {
        grid[i] = (int*)malloc(c * sizeof(int));
    }

    init_grid(grid, r, c);

    for(i = 0; i < 1000; i++)
    {
        draw_grid(grid, r, c);

        switch(direction)
        {
            case 0:
                x_change = speed;
                y_change = 0;
                break;
            case 1:
                x_change = -speed;
                y_change = 0;
                break;
            case 2:
                x_change = 0;
                y_change = speed;
                break;
            case 3:
                x_change = 0;
                y_change = -speed;
                break;
        }

        move_robot(grid, x_change, y_change, r, c);

        direction = (direction + 1) % 4;
        sleep(speed);
    }

    return 0;
}

void init_grid(int **grid, int r, int c)
{
    int i, j;
    for(i = 0; i < r; i++)
    {
        for(j = 0; j < c; j++)
        {
            grid[i][j] = 0;
        }
    }
}

void move_robot(int **grid, int x_change, int y_change, int r, int c)
{
    int x = 0, y = 0;
    x += x_change;
    y += y_change;

    if(x < 0 || x >= r)
    {
        x_change = -x_change;
    }

    if(y < 0 || y >= c)
    {
        y_change = -y_change;
    }

    grid[x][y] = 1;
}