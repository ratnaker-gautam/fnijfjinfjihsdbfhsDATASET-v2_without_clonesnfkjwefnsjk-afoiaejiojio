//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Constants
#define ROWS 10
#define COLS 10
#define MAX_ITER 1000

// Types
typedef struct {
    int x, y;
} Point;

// Functions
void print_maze(int maze[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d ", maze[i][j]);
        }
        printf("\n");
    }
}

Point get_random_point() {
    Point point;
    point.x = rand() % COLS;
    point.y = rand() % ROWS;
    return point;
}

Point get_neighbor(int maze[ROWS][COLS], Point point) {
    Point neighbor;
    int direction = rand() % 4;
    switch (direction) {
        case 0:
            neighbor.x = point.x + 1;
            neighbor.y = point.y;
            break;
        case 1:
            neighbor.x = point.x - 1;
            neighbor.y = point.y;
            break;
        case 2:
            neighbor.x = point.x;
            neighbor.y = point.y + 1;
            break;
        case 3:
            neighbor.x = point.x;
            neighbor.y = point.y - 1;
            break;
    }
    if (neighbor.x < 0 || neighbor.x >= COLS || neighbor.y < 0 || neighbor.y >= ROWS || maze[neighbor.y][neighbor.x] != 0) {
        return get_neighbor(maze, point);
    }
    return neighbor;
}

int main() {
    srand(time(NULL));

    int maze[ROWS][COLS];
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            maze[i][j] = 1;
        }
    }

    Point start = get_random_point();
    maze[start.y][start.x] = 0;

    Point current = start;
    int iter = 0;
    while (iter < MAX_ITER) {
        Point neighbor = get_neighbor(maze, current);
        maze[neighbor.y][neighbor.x] = 0;
        current = neighbor;
        iter++;
    }

    print_maze(maze);

    return 0;
}