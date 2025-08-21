//MISTRAL-7B DATASET v1.0 Category: Maze Route Finder ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#define WIDTH 21
#define HEIGHT 11

typedef struct {
    int x, y;
} point;

bool maze[WIDTH][HEIGHT];
point stack[WIDTH * HEIGHT / 2];
int top = 0;

point start = {1, 1}, end = {WIDTH - 2, HEIGHT - 2};

void print_maze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf(maze[j][i] ? "#" : " ");
        }
        printf("\n");
    }
}

bool is_valid_move(int x, int y) {
    return x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT && !maze[x][y];
}

void dfs(int x, int y) {
    maze[x][y] = true;
    stack[top++] = (point){x, y};

    int dx[4] = {1, -1, -1, 1};
    int dy[4] = {-1, -1, 1, 1};

    for (int i = 0; i < 4; i++) {
        int nx = x + dx[i], ny = y + dy[i];
        if (is_valid_move(nx, ny)) {
            dfs(nx, ny);
            if (nx == end.x && ny == end.y) {
                while (top > 0) {
                    printf("%c%c", stack[--top].x + 'A', stack[top].y + '1');
                }
                return;
            }
        }
    }

    top--;
}

int main() {
    srand(time(NULL));

    memset(maze, 0, sizeof(maze));

    for (int i = 0; i < WIDTH; i++) {
        maze[i][rand() % HEIGHT] = true;
        maze[i][HEIGHT - 1] = true;
    }

    for (int i = 0; i < HEIGHT; i++) {
        maze[0][i] = true;
        maze[WIDTH - 1][i] = true;
    }

    maze[start.x][start.y] = true;

    dfs(start.x, start.y);

    if (top > 0) {
        printf("Error: could not find a path from start to end.\n");
        return 1;
    }

    print_maze();

    return 0;
}