//MISTRAL-7B DATASET v1.0 Category: Game ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#define WIDTH 41
#define HEIGHT 21

char maze[HEIGHT][WIDTH];
int visited[HEIGHT][WIDTH];
int stack[WIDTH * HEIGHT];
int top = 0;
int startx, starty;

void dfs(int x, int y) {
    visited[y][x] = true;
    maze[y][x] = ' ';
    int dirs[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};

    for (int i = 0; i < 4; i++) {
        int nx = x + dirs[i][0];
        int ny = y + dirs[i][1];

        if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT && !visited[ny][nx] && maze[ny][nx] != ' ') {
            stack[top++] = x * HEIGHT + y;
            dfs(nx, ny);
            maze[y][x] = maze[y][x] == '.' ? '.' : ' ';
            maze[y][x] = maze[y][x] == ' ' ? '.' : maze[y][x];
        }
    }
}

void print_maze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(maze[i][j]);
        }
        putchar('\n');
    }
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = (i < 2 || i > HEIGHT - 3 || j < 2 || j > WIDTH - 3) ? '#' : '.';
        }
    }

    startx = rand() % (WIDTH - 4) + 2;
    starty = rand() % (HEIGHT - 4) + 2;
    maze[starty][startx] = 'S';

    top = 0;
    dfs(startx, starty);
    maze[starty][startx] = '.';

    printf("Generated Maze:\n");
    print_maze();

    return 0;
}