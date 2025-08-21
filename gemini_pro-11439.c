//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: light-weight
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 25
#define WIDTH 50

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    bool top;
    bool right;
    bool bottom;
    bool left;
} Walls;

Point stack[HEIGHT * WIDTH];
int stack_size = 0;

Walls maze[HEIGHT][WIDTH];

void push(Point point) {
    stack[stack_size++] = point;
}

Point pop() {
    return stack[--stack_size];
}

bool is_valid(Point point) {
    return point.x >= 0 && point.x < WIDTH && point.y >= 0 && point.y < HEIGHT;
}

bool is_visited(Point point) {
    return maze[point.y][point.x].top || maze[point.y][point.x].right || maze[point.y][point.x].bottom || maze[point.y][point.x].left;
}

void remove_walls(Point point1, Point point2) {
    if (point1.x == point2.x) {
        if (point1.y > point2.y) {
            maze[point1.y][point1.x].top = false;
        } else {
            maze[point2.y][point2.x].bottom = false;
        }
    } else {
        if (point1.x > point2.x) {
            maze[point1.y][point1.x].left = false;
        } else {
            maze[point2.y][point2.x].right = false;
        }
    }
}

void generate_maze() {
    srand(time(NULL));

    Point point = { .x = 0, .y = 0 };
    push(point);

    while (stack_size > 0) {
        Point point = pop();

        if (is_visited(point)) {
            continue;
        }

        maze[point.y][point.x].top = true;
        maze[point.y][point.x].right = true;
        maze[point.y][point.x].bottom = true;
        maze[point.y][point.x].left = true;

        Point neighbors[4];
        int neighbor_count = 0;

        if (is_valid((Point) { .x = point.x, .y = point.y - 1 })) {
            neighbors[neighbor_count++] = (Point) { .x = point.x, .y = point.y - 1 };
        }
        if (is_valid((Point) { .x = point.x + 1, .y = point.y })) {
            neighbors[neighbor_count++] = (Point) { .x = point.x + 1, .y = point.y };
        }
        if (is_valid((Point) { .x = point.x, .y = point.y + 1 })) {
            neighbors[neighbor_count++] = (Point) { .x = point.x, .y = point.y + 1 };
        }
        if (is_valid((Point) { .x = point.x - 1, .y = point.y })) {
            neighbors[neighbor_count++] = (Point) { .x = point.x - 1, .y = point.y };
        }

        if (neighbor_count > 0) {
            int index = rand() % neighbor_count;
            push(neighbors[index]);
            remove_walls(point, neighbors[index]);
        }
    }
}

void print_maze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (maze[i][j].top) {
                printf("+---+");
            } else {
                printf("+   +");
            }
        }
        printf("\n");

        for (int j = 0; j < WIDTH; j++) {
            if (maze[i][j].left) {
                printf("|   ");
            } else {
                printf("    ");
            }
        }
        printf("|\n");
    }

    for (int j = 0; j < WIDTH; j++) {
        printf("+---+");
    }
    printf("\n");
}

int main() {
    generate_maze();
    print_maze();
    return 0;
}