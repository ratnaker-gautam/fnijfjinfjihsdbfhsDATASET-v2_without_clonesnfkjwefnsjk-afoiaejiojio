//MISTRAL-7B DATASET v1.0 Category: Procedurally Generated Maze ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 11
#define LEFT 0
#define RIGHT 1
#define UP 2
#define DOWN 3

typedef struct {
    int x, y;
} point;

int maze[WIDTH][HEIGHT];
point stack[WIDTH * HEIGHT / 2];
int top = -1;

void print_maze() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++)
            printf(maze[j][i] == 0 ? "%3c" : "%3s", maze[j][i] == 1 ? '#' : ' ');
        printf("\n");
    }
}

void recursive_backtracking(int x, int y) {
    maze[x][y] = 1;
    int dx[4] = {-1, 1, 1, -1};
    int dy[4] = {-1, -1, 1, 1};

    for (int i = 0; i < 4; i++) {
        int nx = x + dx[i], ny = y + dy[i];

        if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT && maze[nx][ny] == 0) {
            stack[++top] = (point){x, y};
            maze[nx][ny] = 1;
            recursive_backtracking(nx, ny);
        }
    }
}

void generate_maze() {
    srand(time(NULL));
    maze[WIDTH / 2][HEIGHT / 2] = 1;

    recursive_backtracking(WIDTH / 2, HEIGHT / 2);
}

void solve_maze(int x, int y) {
    maze[x][y] = 2;

    int dx[4] = {-1, 1, 1, -1};
    int dy[4] = {-1, -1, 1, 1};

    while (stack[top].x != x || stack[top].y != y) {
        int nx = stack[top--].x, ny = stack[top--].y;

        for (int i = 0; i < 4; i++) {
            int ax = nx + dx[i], ay = ny + dy[i];

            if (ax >= 0 && ax < WIDTH && ay >= 0 && ay < HEIGHT &&
                maze[ax][ay] != 2 && maze[ax][ay] != -1) {
                maze[ax][ay] = 2;
                solve_maze(ax, ay);
                break;
            }
        }
    }
}

int main() {
    generate_maze();
    print_maze();
    printf("\nSolution:\n");
    solve_maze(0, 0);
    print_maze();

    return 0;
}