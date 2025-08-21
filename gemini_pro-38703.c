//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20

int maze[WIDTH][HEIGHT];

void init_maze() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            maze[i][j] = 1;
        }
    }
}

void print_maze() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            printf("%d ", maze[i][j]);
        }
        printf("\n");
    }
}

void generate_maze() {
    srand(time(NULL));

    int x = 0, y = 0;
    int dx[] = {0, 1, 0, -1};
    int dy[] = {1, 0, -1, 0};

    int stack[WIDTH * HEIGHT][2];
    int top = 0;

    while (top > 0 || maze[x][y] == 1) {
        if (maze[x][y] == 1) {
            maze[x][y] = 0;
            stack[top][0] = x;
            stack[top][1] = y;
            top++;
        }

        int dir = rand() % 4;
        int nx = x + dx[dir];
        int ny = y + dy[dir];

        if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT && maze[nx][ny] == 1) {
            x = nx;
            y = ny;
        } else {
            top--;
            if (top >= 0) {
                x = stack[top][0];
                y = stack[top][1];
            }
        }
    }
}

int main() {
    init_maze();
    generate_maze();
    print_maze();

    return 0;
}