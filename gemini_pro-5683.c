//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: genius
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

char maze[HEIGHT][WIDTH];
int visited[HEIGHT][WIDTH];

typedef struct {
    int x, y;
} point;

point stack[WIDTH * HEIGHT];
int stack_top = 0;

void init_maze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = '#';
            visited[i][j] = 0;
        }
    }
}

void print_maze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

point get_random_neighbor(point p) {
    int dx[] = {0, 1, 0, -1};
    int dy[] = {1, 0, -1, 0};
    int index = rand() % 4;
    return (point) {p.x + dx[index], p.y + dy[index]};
}

void generate_maze() {
    srand(time(NULL));
    init_maze();

    point start = {0, 0};
    stack[stack_top++] = start;

    while (stack_top > 0) {
        point current = stack[--stack_top];
        visited[current.y][current.x] = 1;

        point neighbor = get_random_neighbor(current);
        while (!visited[neighbor.y][neighbor.x]) {
            maze[current.y][current.x] = ' ';
            maze[(current.y + neighbor.y) / 2][(current.x + neighbor.x) / 2] = ' ';
            current = neighbor;
            visited[current.y][current.x] = 1;
            stack[stack_top++] = current;
            neighbor = get_random_neighbor(current);
        }
    }
}

int main() {
    generate_maze();
    print_maze();
    return 0;
}