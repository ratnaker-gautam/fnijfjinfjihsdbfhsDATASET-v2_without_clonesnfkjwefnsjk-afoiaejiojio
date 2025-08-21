//Falcon-180B DATASET v1.0 Category: Procedurally Generated Maze ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define W 80
#define H 25

char maze[H][W];

void init_maze()
{
    int i, j;

    for (i = 0; i < H; i++) {
        for (j = 0; j < W; j++) {
            maze[i][j] = '#';
        }
    }
}

void print_maze()
{
    int i, j;

    for (i = 0; i < H; i++) {
        for (j = 0; j < W; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

void generate_maze()
{
    int x, y, cnt = 0;
    int dir[4][2] = {{0, 1}, {0, -1}, {1, 0}, {-1, 0}};
    int start_x, start_y;

    srand(time(NULL));
    start_x = rand() % H;
    start_y = rand() % W;

    maze[start_x][start_y] = 'S';
    maze[start_x + 1][start_y] = '.';

    while (cnt < H * W - 5) {
        x = rand() % H;
        y = rand() % W;

        if (maze[x][y] == '#') {
            int k;

            for (k = 0; k < 4; k++) {
                int nx = x + dir[k][0];
                int ny = y + dir[k][1];

                if (nx >= 0 && nx < H && ny >= 0 && ny < W && maze[nx][ny] == '#') {
                    maze[x][y] = '.';
                    maze[nx][ny] = '.';
                    cnt += 2;
                }
            }
        }
    }

    maze[start_x][start_y + 1] = '.';
    maze[start_x + 1][start_y + 1] = 'E';
}

int main()
{
    init_maze();
    generate_maze();
    print_maze();

    return 0;
}