//MISTRAL-7B DATASET v1.0 Category: Procedurally Generated Maze ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 31
#define HEIGHT 16
#define WALL 0
#define PATH 1

int maze[WIDTH][HEIGHT];
int visited[WIDTH][HEIGHT];
int stack[WIDTH * HEIGHT];
int top = 0;
int x, y;

void generate_maze(int start_x, int start_y) {
    maze[start_x][start_y] = PATH;
    visited[start_x][start_y] = 1;

    stack[top++] = start_x;
    stack[top++] = start_y;

    while (top > 0) {
        x = stack[top - 1];
        y = stack[top - 2];

        int dx[4] = {-1, 0, 1, 0};
        int dy[4] = {0, 1, 0, -1};

        for (int i = 0; i < 4; i++) {
            int nx = x + dx[i];
            int ny = y + dy[i];

            if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT &&
                maze[nx][ny] == WALL && visited[nx][ny] == 0) {
                maze[(x + nx) / 2][(y + ny) / 2] = PATH;
                visited[nx][ny] = 1;
                stack[top++] = nx;
                stack[top++] = ny;
            }
        }

        maze[x][y] = PATH;
        visited[x][y] = 1;
        top--;
    }
}

void print_maze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf(maze[j][i] == WALL ? "%c" : " %c", maze[j][i] == WALL ? '#' : ' ');
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            maze[i][j] = WALL;
            visited[i][j] = 0;
        }
    }

    generate_maze(rand() % WIDTH, rand() % HEIGHT);
    print_maze();

    return 0;
}