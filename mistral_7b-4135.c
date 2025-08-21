//MISTRAL-7B DATASET v1.0 Category: Bitwise operations ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 41
#define HEIGHT 21
#define WALL 0xFF
#define PATH 0x00

typedef unsigned char cell;

cell maze[HEIGHT][WIDTH];
int visited[HEIGHT][WIDTH];
int x, y, dx[4] = {-1, 0, 1, 0}, dy[4] = {0, 1, 0, -1};

void dfs(int a, int b) {
    visited[a][b] = 1;
    maze[a][b] = PATH;

    for (int i = 0; i < 4; i++) {
        int nx = a + dx[i], ny = b + dy[i];

        if (nx >= 0 && nx < HEIGHT && ny >= 0 && ny < WIDTH &&
            maze[nx][ny] == WALL && !visited[nx][ny]) {
            dfs(nx, ny);
        }
    }
}

void generate_maze(int a, int b) {
    srand(time(NULL) ^ (a * WIDTH + b));

    if (maze[a][b] == WALL) {
        int rand_x, rand_y;

        do {
            rand_x = rand() % 4;
            rand_y = rand() % 4;
        } while ((x = a + dx[rand_x], y = b + dy[rand_y]) || visited[x][y]);

        int temp = maze[a][b] ^ maze[x][y];
        maze[a][b] = maze[x][y] = temp;
        generate_maze(x, y);
    }
}

int main() {
    for (int i = 0; i < HEIGHT; i++)
        for (int j = 0; j < WIDTH; j++)
            maze[i][j] = WALL;

    x = 1, y = 1;
    dfs(x, y);
    generate_maze(1, 1);

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++)
            printf(maze[i][j] == WALL ? "#" : " ");
        printf("\n");
    }

    return 0;
}