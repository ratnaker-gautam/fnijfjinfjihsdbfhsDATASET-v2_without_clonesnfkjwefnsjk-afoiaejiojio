//MISTRAL-7B DATASET v1.0 Category: Maze Route Finder ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 50
#define MAZE_SIZE (WIDTH * HEIGHT)
#define START_X 1
#define START_Y 1
#define END_X WIDTH - 2
#define END_Y HEIGHT - 2

typedef struct {
    int x, y;
} Point;

char maze[HEIGHT][WIDTH];
bool visited[HEIGHT][WIDTH];
Point stack[MAZE_SIZE];
int top;

void print_maze() {
    int i, j;
    for (i = 0; i < HEIGHT; ++i) {
        for (j = 0; j < WIDTH; ++j) {
            putchar(maze[i][j]);
            putchar(visited[i][j] ? '.' : ' ');
        }
        putchar('\n');
    }
}

bool is_valid_move(int x, int y) {
    return x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT && maze[y][x] != '#';
}

void dfs(int x, int y) {
    visited[y][x] = true;
    stack[top++] = (Point){x, y};
    maze[y][x] = '.' ;

    int dx[4] = {-1, 0, 1, 0};
    int dy[4] = {0, 1, 0, -1};

    for (int i = 0; i < 4; ++i) {
        int nx = x + dx[i], ny = y + dy[i];
        if (is_valid_move(nx, ny)) {
            dfs(nx, ny);
        }
    }
}

bool find_path() {
    top = 0;
    memset(visited, false, sizeof(visited));

    dfs(START_X, START_Y);

    if (visited[END_Y][END_X]) {
        print_maze();
        return true;
    }

    return false;
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            maze[i][j] = rand() % 2 ? '.' : '#';
        }
    }

    maze[START_Y][START_X] = '.';
    maze[END_Y][END_X] = 'E';

    if (find_path()) {
        printf("Found path!\n");
    } else {
        printf("No path found.\n");
    }

    return 0;
}