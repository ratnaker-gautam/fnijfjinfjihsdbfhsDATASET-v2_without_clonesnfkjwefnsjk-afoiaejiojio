//Code Llama-13B DATASET v1.0 Category: Maze Route Finder ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 10
#define MAX_DEPTH 10

typedef struct {
    int x;
    int y;
    int visited;
} cell_t;

void print_maze(cell_t maze[WIDTH][HEIGHT]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (maze[i][j].visited) {
                printf("  ");
            } else {
                printf("# ");
            }
        }
        printf("\n");
    }
}

void print_route(cell_t maze[WIDTH][HEIGHT], int x, int y) {
    if (maze[x][y].visited) {
        printf("Visited cell (%d, %d)\n", x, y);
        return;
    }
    maze[x][y].visited = 1;
    printf("Visiting cell (%d, %d)\n", x, y);
    print_route(maze, x - 1, y);
    print_route(maze, x + 1, y);
    print_route(maze, x, y - 1);
    print_route(maze, x, y + 1);
}

int main() {
    srand(time(NULL));
    cell_t maze[WIDTH][HEIGHT];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j].x = i;
            maze[i][j].y = j;
            maze[i][j].visited = 0;
        }
    }
    print_maze(maze);
    print_route(maze, 0, 0);
    return 0;
}