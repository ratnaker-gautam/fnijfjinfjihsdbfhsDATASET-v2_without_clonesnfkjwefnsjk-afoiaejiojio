//MISTRAL-7B DATASET v1.0 Category: Maze Route Finder ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define WIDTH 31
#define HEIGHT 11

typedef struct {
    int x, y;
} point;

char maze[HEIGHT][WIDTH];
point stack[WIDTH * HEIGHT / 2];
int top = 0;

void print_maze() {
    int i, j;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

bool is_valid(int x, int y) {
    return x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT && maze[y][x] != '#';
}

void dfs(int x, int y) {
    maze[y][x] = ' ';
    stack[top++] = (point){x, y};

    int dx[4] = {1, -1, 1, -1};
    int dy[4] = {1, 1, -1, -1};

    for (int i = 0; i < 4; i++) {
        int nx = x + dx[i], ny = y + dy[i];

        if (is_valid(nx, ny)) {
            maze[ny][nx] = ' ';
            dfs(nx, ny);
        }
    }
}

void find_path(int start_x, int start_y) {
    dfs(start_x, start_y);
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = (rand() % 2) ? '.' : '#';
        }
        maze[i][rand() % WIDTH] = 'S';
        maze[i][rand() % WIDTH] = ' ';
    }

    int start_x = rand() % WIDTH, start_y = rand() % HEIGHT;

    find_path(start_x, start_y);

    print_maze();

    point goal = stack[top - 1];
    maze[goal.y][goal.x] = 'E';

    while (top > 0) {
        point curr = stack[--top];
        maze[curr.y][curr.x] = '.';
    }

    print_maze();

    return 0;
}