//MISTRAL-7B DATASET v1.0 Category: Procedurally Generated Maze ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define WIDTH 21
#define HEIGHT 21

typedef struct {
    int x, y;
} point;

char maze[HEIGHT][WIDTH];

void print_maze() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++)
            putchar(maze[i][j]);
        putchar('\n');
    }
}

point random_neighbor(point p) {
    point neighbors[4];
    int count = 0;

    if (p.x > 0 && maze[p.y][p.x - 1] != '#') {
        neighbors[count++] = (point){p.x - 1, p.y};
    }

    if (p.x < WIDTH - 1 && maze[p.y][p.x + 1] != '#') {
        neighbors[count++] = (point){p.x + 1, p.y};
    }

    if (p.y > 0 && maze[p.y - 1][p.x] != '#') {
        neighbors[count++] = (point){p.x, p.y - 1};
    }

    if (p.y < HEIGHT - 1 && maze[p.y + 1][p.x] != '#') {
        neighbors[count++] = (point){p.x, p.y + 1};
    }

    if (count > 0)
        return neighbors[rand() % count];
    else
        return (point){-1, -1};
}

void generate_maze(point start) {
    point stack[WIDTH * HEIGHT / 2];
    int top = 0;
    point current = start;
    maze[start.y][start.x] = ' ';

    while (true) {
        point next = random_neighbor(current);

        if (next.x == -1 && next.y == -1) {
            if (top > 0) {
                current = stack[--top];
            } else {
                break;
            }
            maze[current.y][current.x] = ' ';
        } else {
            maze[next.y][next.x] = ' ';
            stack[top++] = current;
            current = next;
        }
    }
}

int main() {
    srand(time(NULL));
    point start = (point){1, 1};

    for (int i = 0; i < HEIGHT; i++)
        for (int j = 0; j < WIDTH; j++)
            maze[i][j] = '#';

    generate_maze(start);
    print_maze();

    return 0;
}