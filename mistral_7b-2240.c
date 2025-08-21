//MISTRAL-7B DATASET v1.0 Category: Procedurally Generated Maze ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#define WIDTH 31
#define HEIGHT 21

typedef struct {
    int x, y;
} point;

char maze[HEIGHT][WIDTH];
bool visited[HEIGHT][WIDTH];
point stack[WIDTH * HEIGHT];
int top = 0;

void die(const char *msg) {
    fprintf(stderr, "%s", msg);
    exit(1);
}

void print_maze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(maze[y][x]);
        }
        putchar('\n');
    }
}

void dfs(int x, int y) {
    visited[y][x] = true;
    maze[y][x] = ' ';

    stack[top++] = (point){x, y};

    int dx[4] = {-1, 1, 1, -1};
    int dy[4] = {-1, -1, 1, 1};

    for (int i = 0; i < 4; i++) {
        int nx = x + dx[i], ny = y + dy[i];

        if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT && !visited[ny][nx]) {
            maze[ny][nx] = ' ';
            dfs(nx, ny);
            maze[y][x] = (i & 1) ? '+' : '|';
        }
    }
}

int main() {
    srand(time(NULL));

    for (int y = 0; y < HEIGHT; y++)
        for (int x = 0; x < WIDTH; x++)
            maze[y][x] = (x == 0 || x == WIDTH - 1 || y == 0 || y == HEIGHT - 1)
                            ? '#' : '>';

    int start_x = rand() % (WIDTH - 2) + 1, start_y = rand() % (HEIGHT - 2) + 1;
    maze[start_y][start_x] = 'S';

    dfs(start_x, start_y);

    print_maze();

    return 0;
}