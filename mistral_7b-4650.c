//MISTRAL-7B DATASET v1.0 Category: Procedurally Generated Maze ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define WIDTH 30
#define HEIGHT 20

typedef struct {
    int x, y;
} point;

char maze[HEIGHT][WIDTH];
point stack[WIDTH * HEIGHT / 2];
int top = 0;

void print_maze() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++)
            putchar(maze[i][j]);
        putchar('\n');
    }
}

void push(point p) {
    stack[top++] = p;
}

point pop() {
    return stack[--top];
}

void add_wall(int x, int y) {
    maze[y][x] = '#';
}

int is_valid(int x, int y) {
    return x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT && maze[y][x] != '#';
}

void random_walk(int x, int y) {
    point p;
    int dx[] = {-1, 0, 1, 0};
    int dy[] = {0, 1, 0, -1};

    p.x = x;
    p.y = y;

    while (1) {
        int d = rand() % 4;
        int nx = p.x + dx[d];
        int ny = p.y + dy[d];

        if (!is_valid(nx, ny)) {
            add_wall(p.x, p.y);
            break;
        }

        push(p);
        p.x = nx;
        p.y = ny;
    }

    if (top > 1) {
        point last = pop();
        maze[last.y][last.x] = ' ';
        random_walk(p.x, p.y);
    }
}

int main() {
    srand(time(NULL));
    int start_x = rand() % WIDTH;
    int start_y = rand() % HEIGHT;

    for (int i = 0; i < HEIGHT; i++)
        for (int j = 0; j < WIDTH; j++)
            maze[i][j] = ' ';

    add_wall(0, 0);
    add_wall(WIDTH - 1, 0);
    add_wall(0, HEIGHT - 1);
    add_wall(WIDTH - 1, HEIGHT - 1);

    random_walk(start_x, start_y);

    print_maze();

    return 0;
}