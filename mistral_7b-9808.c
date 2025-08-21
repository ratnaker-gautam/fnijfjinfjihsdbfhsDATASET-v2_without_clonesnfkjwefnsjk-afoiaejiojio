//MISTRAL-7B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 25
#define HEIGHT 15

typedef struct {
    int x, y;
} point;

void generate_maze(int maze[WIDTH][HEIGHT], int visited[WIDTH][HEIGHT], point stack[WIDTH * HEIGHT], int top, int x, int y) {
    maze[x][y] = 0;
    visited[x][y] = 1;
    stack[top++] = (point){x, y};

    for (int dx = -2; dx <= 2; ++dx) {
        for (int dy = -2; dy <= 2; ++dy) {
            int nx = x + dx, ny = y + dy;

            if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT && maze[nx][ny] && !visited[nx][ny]) {
                maze[nx][ny] = 0;
                visited[nx][ny] = 1;
                stack[top++] = (point){nx, ny};
                generate_maze(maze, visited, stack, top, nx, ny);
            }
        }
    }
}

int main() {
    srand(time(NULL));

    int maze[WIDTH][HEIGHT], visited[WIDTH][HEIGHT];

    for (int x = 0; x < WIDTH; ++x) {
        for (int y = 0; y < HEIGHT; ++y) {
            maze[x][y] = 1;
            visited[x][y] = 0;
        }
    }

    point stack[WIDTH * HEIGHT];
    int top = 0;

    generate_maze(maze, visited, stack, top, rand() % WIDTH, rand() % HEIGHT);

    for (int x = 0; x < WIDTH; ++x) {
        for (int y = 0; y < HEIGHT; ++y) {
            printf("%d", maze[x][y]);
        }
        printf("\n");
    }

    return 0;
}