//MISTRAL-7B DATASET v1.0 Category: Procedurally Generated Maze ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 25
#define HEIGHT 25

typedef struct {
    int x, y;
} point;

int maze[WIDTH][HEIGHT];

void print_maze() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (maze[j][i] == 0)
                printf("  ##");
            else if (maze[j][i] == 1)
                printf(" %s%s", j % 5 == 0 ? "\n|" : "", i % 5 == 0 ? "---" : "");
            else
                printf(" %d", maze[j][i]);
        }
        printf("\n");
    }
}

point random_neighbor(point p) {
    point neighbors[4];
    int i, count = 0;

    neighbors[0] = (point){p.x, p.y - 2};
    neighbors[1] = (point){p.x + 2, p.y};
    neighbors[2] = (point){p.x, p.y + 2};
    neighbors[3] = (point){p.x - 2, p.y};

    for (i = 0; i < 4; i++) {
        if (maze[neighbors[i].x][neighbors[i].y] == 0 && (i != 1 || p.x % 2 || p.y % 2)) {
            return neighbors[i];
        }
    }

    return (point){-1, -1};
}

void generate_maze(point start) {
    point stack[WIDTH * HEIGHT / 2];
    int top = 0;
    point current = start;
    maze[start.x][start.y] = 2;

    stack[top++] = current;

    while (top > 0) {
        current = stack[--top];

        point neighbor = random_neighbor(current);
        if (neighbor.x != -1) {
            maze[neighbor.x][neighbor.y] = 2;
            maze[current.x][current.y] = 1;
            stack[top++] = neighbor;
            stack[top++] = current;
        }
    }
}

int main() {
    srand(time(NULL));

    point start = (point){rand() % WIDTH, rand() % HEIGHT};

    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            maze[i][j] = 0;
        }
    }

    generate_maze(start);

    printf("Generated Maze:\n");
    print_maze();

    return 0;
}