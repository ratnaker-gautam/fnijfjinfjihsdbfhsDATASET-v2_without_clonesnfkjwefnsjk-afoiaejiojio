//MISTRAL-7B DATASET v1.0 Category: Procedurally Generated Maze ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 31
#define HEIGHT 21
#define START_X 1
#define START_Y 1
#define END_X WIDTH - 2
#define END_Y HEIGHT - 2

typedef struct {
    int x, y;
} point;

void print_maze(char maze[WIDTH][HEIGHT]);
bool is_valid_move(int x, int y, char maze[WIDTH][HEIGHT]);
void dfs(int x, int y, char maze[WIDTH][HEIGHT], point stack[WIDTH * HEIGHT / 2]);
void generate_maze(char maze[WIDTH][HEIGHT]);

char maze[WIDTH][HEIGHT];
point stack[WIDTH * HEIGHT / 2];
int top = -1;

int main() {
    srand(time(NULL));
    generate_maze(maze);
    print_maze(maze);
    return 0;
}

void print_maze(char maze[WIDTH][HEIGHT]) {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            printf("%c", maze[j][i]);
        }
        printf("\n");
    }
}

bool is_valid_move(int x, int y, char maze[WIDTH][HEIGHT]) {
    return x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT && maze[x][y] == '#';
}

void dfs(int x, int y, char maze[WIDTH][HEIGHT], point stack[WIDTH * HEIGHT / 2]) {
    maze[x][y] = ' ';

    stack[++top].x = x;
    stack[top].y = y;

    int dx[4] = {-1, 0, 1, 0};
    int dy[4] = {0, 1, 0, -1};

    for (int i = 0; i < 4; ++i) {
        int nx = x + dx[i], ny = y + dy[i];

        if (is_valid_move(nx, ny, maze)) {
            maze[nx][ny] = ' ';
            dfs(nx, ny, maze, stack);
        }
    }
}

void generate_maze(char maze[WIDTH][HEIGHT]) {
    maze[START_X][START_Y] = 'S';
    stack[0].x = START_X;
    stack[0].y = START_Y;
    top = 1;

    dfs(START_X, START_Y, maze, stack);

    maze[END_X][END_Y] = 'E';
}