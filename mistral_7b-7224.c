//MISTRAL-7B DATASET v1.0 Category: Procedurally Generated Maze ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 11

char maze[WIDTH][HEIGHT];
int visited[WIDTH][HEIGHT];
int x, y, dx[4] = {-1, 0, 1, 0}, dy[4] = {0, 1, 0, -1};

void print_maze() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++)
            putchar(maze[j][i]);
        putchar('\n');
    }
}

void recursive_backtracking(int current_x, int current_y) {
    if (maze[current_x][current_y] == '#')
        return;

    maze[current_x][current_y] = ' ';
    visited[current_x][current_y] = 1;

    int next_x, next_y;
    for (int i = 0; i < 4; i++) {
        next_x = current_x + dx[i];
        next_y = current_y + dy[i];

        if (next_x >= 0 && next_x < WIDTH && next_y >= 0 && next_y < HEIGHT &&
            maze[next_x][next_y] == '#' && !visited[next_x][next_y]) {
            recursive_backtracking(next_x, next_y);
        }
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < WIDTH; i++)
        for (int j = 0; j < HEIGHT; j++)
            maze[i][j] = (rand() % 2) ? '#' : ' ';

    x = 0;
    y = 0;

    while (maze[x][y] != ' ') {
        x += dx[rand() % 4];
        y += dy[rand() % 4];
    }

    visited[x][y] = 1;
    recursive_backtracking(x, y);

    print_maze();

    return 0;
}