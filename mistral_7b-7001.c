//MISTRAL-7B DATASET v1.0 Category: Graph representation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 41
#define HEIGHT 21

typedef struct { int x, y; } point;

char maze[HEIGHT][WIDTH];

void print_maze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++)
            putchar(maze[i][j]);
        putchar('\n');
    }
}

point random_neighbor(point p) {
    point neighbors[4];
    int count = 0;
    neighbors[count++] = (point){p.x - 2, p.y};
    neighbors[count++] = (point){p.x + 2, p.y};
    neighbors[count++] = (point){p.x, p.y - 2};
    neighbors[count++] = (point){p.x, p.y + 2};

    for (int i = 0; i < count; i++)
        if (maze[neighbors[i].y][neighbors[i].x] == '#')
            return neighbors[i];

    return (point){-1, -1};
}

void generate_maze(point start) {
    point stack[WIDTH * HEIGHT / 2];
    int top = 0;

    maze[start.y][start.x] = ' ';
    stack[top++] = start;

    while (top) {
        point current = stack[--top];
        point neighbor = random_neighbor(current);

        if (neighbor.x != -1) {
            maze[neighbor.y][neighbor.x] = ' ';
            maze[current.y + (neighbor.y > current.y ? 1 : -1)][
                current.x + (neighbor.x > current.x ? 1 : -1)
            ] = ' ';
            stack[top++] = current;
            stack[top++] = neighbor;
        }
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < HEIGHT; i++)
        for (int j = 0; j < WIDTH; j++)
            maze[i][j] = '#';

    generate_maze((point){10, 10});
    print_maze();

    return 0;
}