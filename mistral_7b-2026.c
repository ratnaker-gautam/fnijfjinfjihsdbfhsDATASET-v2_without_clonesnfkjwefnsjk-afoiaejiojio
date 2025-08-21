//MISTRAL-7B DATASET v1.0 Category: Procedurally Generated Maze ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#define WIDTH 31
#define HEIGHT 21
#define MEM_SIZE (WIDTH * HEIGHT)
#define BLOCK_SIZE 8

typedef struct {
    int x, y;
} point;

unsigned char maze[MEM_SIZE];
point stack[WIDTH * HEIGHT / 2];
int top = 0;

bool is_valid(int x, int y) {
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) return false;
    if (maze[y * WIDTH + x] & 1) return false;
    return true;
}

void dfs(int x, int y) {
    maze[y * WIDTH + x] = 1;
    point cur = {x, y};
    stack[top++] = cur;

    int dx[4] = {-1, 1, 1, -1};
    int dy[4] = {-1, -1, 1, 1};

    for (int i = 0; i < 4; i++) {
        int nx = x + dx[i], ny = y + dy[i];

        if (is_valid(nx, ny)) {
            maze[ny * WIDTH + nx] |= (maze[y * WIDTH + x] >> (2 * i + 1));
            dfs(nx, ny);
        }
    }
}

void print_maze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int idx = y * WIDTH + x;
            printf("%c", maze[idx] & 1 ? ' ' : '#');
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < MEM_SIZE; i++) maze[i] = 0;

    int start_x, start_y;
    do {
        start_x = rand() % WIDTH;
        start_y = rand() % HEIGHT;
    } while (maze[start_y * WIDTH + start_x] & 1);

    maze[start_y * WIDTH + start_x] = 1;

    dfs(start_x, start_y);

    printf("Generated maze:\n");
    print_maze();

    return 0;
}