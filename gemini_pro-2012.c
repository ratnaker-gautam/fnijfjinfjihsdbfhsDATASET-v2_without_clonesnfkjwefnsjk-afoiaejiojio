//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: portable
#include <stdlib.h>
#include <stdbool.h>
#include <stdio.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 50

typedef struct {
    int x;
    int y;
} point;

typedef struct {
    point *points;
    int count;
} stack;

void init_stack(stack *s) {
    s->points = malloc(sizeof(point) * 100);
    s->count = 0;
}

void push(stack *s, point p) {
    s->points[s->count] = p;
    s->count++;
}

point pop(stack *s) {
    s->count--;
    return s->points[s->count];
}

bool is_empty(stack *s) {
    return s->count == 0;
}

void free_stack(stack *s) {
    free(s->points);
}

int maze[WIDTH][HEIGHT];

void init_maze() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            maze[i][j] = 1;
        }
    }
}

void print_maze() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            printf("%d ", maze[i][j]);
        }
        printf("\n");
    }
}

bool is_valid_move(int x, int y) {
    return x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT && maze[x][y] == 1;
}

point get_random_neighbor(int x, int y) {
    int directions[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
    int index = rand() % 4;
    int nx = x + directions[index][0];
    int ny = y + directions[index][1];
    while (!is_valid_move(nx, ny)) {
        index = rand() % 4;
        nx = x + directions[index][0];
        ny = y + directions[index][1];
    }
    return (point){nx, ny};
}

void generate_maze() {
    stack s;
    init_stack(&s);
    point start = {0, 0};
    push(&s, start);
    maze[start.x][start.y] = 0;
    while (!is_empty(&s)) {
        point current = pop(&s);
        point next = get_random_neighbor(current.x, current.y);
        maze[next.x][next.y] = 0;
        maze[(next.x + current.x) / 2][(next.y + current.y) / 2] = 0;
        push(&s, next);
    }
    free_stack(&s);
}

int main() {
    srand(time(NULL));
    init_maze();
    generate_maze();
    print_maze();
    return 0;
}