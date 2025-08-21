//MISTRAL-7B DATASET v1.0 Category: Maze Route Finder ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <unistd.h>
#include <string.h>
#include <ctype.h>

#define WIDTH 21
#define HEIGHT 21
#define MAZE_SIZE (WIDTH * HEIGHT)

typedef struct {
    int x, y;
} Point;

char maze[HEIGHT][WIDTH];
bool visited[HEIGHT][WIDTH];
Point stack[MAZE_SIZE];
int top = -1;

void print_maze() {
    int i, j;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++)
            putchar(maze[i][j] | 32);
        putchar('\n');
    }
    putchar('\n');
}

void dfs(int x, int y) {
    if (x < 0 || x >= HEIGHT || y < 0 || y >= WIDTH)
        return;

    if (!visited[y][x] && maze[y][x] != '#') {
        visited[y][x] = true;
        stack[++top] = (Point){x, y};
        maze[y][x] = ' ';

        if (x > 0 && !visited[y][x - 1] && maze[y][x - 1] != '#')
            dfs(x - 1, y);

        if (x < HEIGHT - 1 && !visited[y][x + 1] && maze[y][x + 1] != '#')
            dfs(x + 1, y);

        if (y > 0 && !visited[y - 1][x] && maze[y - 1][x] != '#')
            dfs(x, y - 1);

        if (y < HEIGHT - 1 && !visited[y + 1][x] && maze[y + 1][x] != '#')
            dfs(x, y + 1);
    }
}

int main() {
    int i, j;
    Point start, end;
    clock_t start_time, end_time;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            maze[i][j] = i % 2 == 0 || j % 2 == 0 ? '#' : ' ';
            if ((i == 1 && j == 1) || (i == HEIGHT - 2 && j == WIDTH - 2)) {
                start = (Point){i, j};
                maze[i][j] = 'S';
            }
            if ((i == HEIGHT - 2 && j == WIDTH - 2) ||
                (i == 1 && j == 1)) {
                end = (Point){i, j};
                maze[i][j] = 'E';
            }
        }
    }

    start_time = clock();
    dfs(start.x, start.y);
    end_time = clock();

    print_maze();

    printf("Total Execution Time: %f seconds\n",
           (float)(end_time - start_time) / CLOCKS_PER_SEC);

    maze[end.y][end.x] = ' ';
    maze[start.y][start.x] = ' ';
    maze[end.y][end.x] = 'E';
    maze[start.y][start.x] = 'S';

    print_maze();

    return 0;
}