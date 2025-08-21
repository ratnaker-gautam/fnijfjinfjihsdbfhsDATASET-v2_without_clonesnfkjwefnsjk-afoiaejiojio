//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10

void createMaze(int maze[ROWS][COLS]);
void printMaze(int maze[ROWS][COLS]);
int checkWin(int maze[ROWS][COLS]);
void movePlayer(int *x, int *y, int direction);

int main()
{
    srand(time(0));
    int maze[ROWS][COLS] = {{0}};
    createMaze(maze);

    int playerX = 0, playerY = 0;
    char key;

    while (1)
    {
        system("clear");
        printMaze(maze);
        printf("Player at (%d, %d)\n", playerX, playerY);

        key = getchar();
        movePlayer(&playerX, &playerY, key);

        if (checkWin(maze))
        {
            printf("Congratulations! You won!\n");
            break;
        }
    }

    return 0;
}

void createMaze(int maze[ROWS][COLS])
{
    for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j < COLS; j++)
        {
            maze[i][j] = 1;
        }
    }

    int x = rand() % ROWS, y = rand() % COLS;
    maze[x][y] = 0;

    while (1)
    {
        int dx[] = {0, 0, 1, -1}, dy[] = {1, -1, 0, 0};
        int nx, ny;

        int count = 0;
        for (int k = 0; k < 4; k++)
        {
            nx = x + dx[k];
            ny = y + dy[k];

            if (nx >= 0 && nx < ROWS && ny >= 0 && ny < COLS && maze[nx][ny] == 1)
            {
                count++;
            }
        }

        if (count == 0) break;

        int direction = rand() % 4;
        movePlayer(&x, &y, direction);
        maze[x][y] = 0;
    }
}

void printMaze(int maze[ROWS][COLS])
{
    for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j < COLS; j++)
        {
            if (maze[i][j] == 1)
            {
                printf("#");
            }
            else
            {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int checkWin(int maze[ROWS][COLS])
{
    int playerX, playerY;
    for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j < COLS; j++)
        {
            if (maze[i][j] == 2)
            {
                return 0;
            }
        }
    }

    return 1;
}

void movePlayer(int *x, int *y, int direction)
{
    switch (direction)
    {
        case 0: // Up
            (*y)--;
            break;
        case 1: // Down
            (*y)++;
            break;
        case 2: // Left
            (*x)--;
            break;
        case 3: // Right
            (*x)++;
            break;
    }
}