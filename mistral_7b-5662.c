//MISTRAL-7B DATASET v1.0 Category: Procedurally Generated Maze ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 11

typedef struct {
    int x, y;
} Point;

char maze[HEIGHT][WIDTH];

void print_maze() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            putchar(maze[i][j]);
            putchar(j == WIDTH - 1 ? '\n' : ' ');
        }
    }
}

Point random_neighbor(Point p) {
    Point neighbors[4];
    int count = 0;
    neighbors[count++] = (Point){p.x - 2, p.y};
    neighbors[count++] = (Point){p.x + 2, p.y};
    neighbors[count++] = (Point){p.x, p.y - 2};
    neighbors[count++] = (Point){p.x, p.y + 2};

    for (int i = 0; i < count; i++) {
        if (maze[neighbors[i].y][neighbors[i].x] == 0)
            return neighbors[i];
    }
    return (Point){-1, -1};
}

void generate_maze(Point p) {
    maze[p.y][p.x] = ' ';

    Point next = random_neighbor(p);
    if (next.x != -1) {
        maze[next.y][next.x] = ' ';
        int dx = next.x - p.x, dy = next.y - p.y;
        for (Point current = p; current.x != next.x || current.y != next.y; current = (Point){current.x + dx / 2, current.y + dy / 2}) {
            maze[current.y][current.x] = ' ';
        }
        generate_maze(next);
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < HEIGHT; i++)
        for (int j = 0; j < WIDTH; j++)
            maze[i][j] = '#';

    maze[1][10] = 'S';
    maze[HEIGHT - 2][WIDTH - 2] = 'E';

    Point start = (Point){1, 10};
    generate_maze(start);

    print_maze();

    return 0;
}