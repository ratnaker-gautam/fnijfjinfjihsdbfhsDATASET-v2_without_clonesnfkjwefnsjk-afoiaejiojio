//MISTRAL-7B DATASET v1.0 Category: Game ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define WIDTH 21
#define HEIGHT 11

typedef struct {
    int x, y;
} point;

char maze[WIDTH][HEIGHT];
point stack[WIDTH * HEIGHT / 2];
int top = 0;

void dfs(int x, int y) {
    maze[x][y] = ' ';
    stack[top++] = (point) {x, y};

    for (int dx = -2; dx <= 2; ++dx) {
        for (int dy = -2; dy <= 2; ++dy) {
            int nx = x + dx, ny = y + dy;
            if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT && maze[nx][ny] != '#') {
                maze[nx][ny] = ' ';
                dfs(nx, ny);
            }
        }
    }
}

void print_maze() {
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            printf(maze[x][y] == '#' ? "#" : maze[x][y] == ' ' ? " " : ".");
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    for (int x = 0; x < WIDTH; ++x) {
        for (int y = 0; y < HEIGHT; ++y) {
            maze[x][y] = '#';
        }
    }

    int start_x = rand() % WIDTH, start_y = rand() % HEIGHT;
    maze[start_x][start_y] = 'S';

    dfs(start_x, start_y);
    maze[WIDTH / 2][HEIGHT / 2] = 'E';

    printf("MAZE\n");
    print_maze();

    return 0;
}