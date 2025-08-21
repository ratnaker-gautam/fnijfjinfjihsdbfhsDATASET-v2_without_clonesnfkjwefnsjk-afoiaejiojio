//MISTRAL-7B DATASET v1.0 Category: Procedurally Generated Maze ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21

typedef struct {
    int x, y;
} Point;

typedef struct {
    bool visited;
    bool wall;
} Cell;

void init_maze(Cell maze[HEIGHT][WIDTH]);
void recursive_backtracking(Cell maze[HEIGHT][WIDTH], Point current, Point start);
void print_maze(Cell maze[HEIGHT][WIDTH]);

int main() {
    srand(time(NULL));
    Cell maze[HEIGHT][WIDTH];
    init_maze(maze);
    recursive_backtracking(maze, (Point){1, 1}, (Point){WIDTH - 2, HEIGHT - 2});
    print_maze(maze);
    return 0;
}

void init_maze(Cell maze[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            maze[i][j].visited = false;
            maze[i][j].wall = true;
        }
    }

    maze[1][1].wall = false;
}

void recursive_backtracking(Cell maze[HEIGHT][WIDTH], Point current, Point start) {
    Point neighbors[4];
    int count = 0;

    if (current.x > 1 && !maze[current.y][current.x - 1].visited) {
        neighbors[count++] = (Point){current.x - 1, current.y};
    }

    if (current.x < WIDTH - 2 && !maze[current.y][current.x + 1].visited) {
        neighbors[count++] = (Point){current.x + 1, current.y};
    }

    if (current.y > 1 && !maze[current.y - 1][current.x].visited) {
        neighbors[count++] = (Point){current.x, current.y - 1};
    }

    if (current.y < HEIGHT - 2 && !maze[current.y + 1][current.x].visited) {
        neighbors[count++] = (Point){current.x, current.y + 1};
    }

    if (count == 0) {
        maze[current.y][current.x].wall = false;
        return;
    }

    int index = rand() % count;
    Point next = neighbors[index];
    maze[current.y][current.x].wall = false;
    recursive_backtracking(maze, next, start);
}

void print_maze(Cell maze[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            if (maze[i][j].wall)
                printf("#");
            else
                printf(" ");
        }
        printf("\n");
    }
}