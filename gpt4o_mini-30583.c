//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define WIDTH 10
#define HEIGHT 10
#define MAX 100

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point points[MAX];
    int size;
} Path;

typedef struct {
    int grid[HEIGHT][WIDTH]; // 0 = free, 1 = obstacle
    Point start;
    Point end;
} Grid;

void init_grid(Grid *grid) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid->grid[i][j] = 0; // Initialize grid to free space
        }
    }
    // Adding some obstacles
    grid->grid[3][1] = 1;
    grid->grid[3][2] = 1;
    grid->grid[3][3] = 1;
    grid->grid[4][3] = 1;
    grid->grid[5][3] = 1;

    grid->start.x = 0; 
    grid->start.y = 0; 
    grid->end.x = 9; 
    grid->end.y = 9; 
}

bool is_valid_move(Grid *grid, int x, int y) {
    return (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT && grid->grid[y][x] == 0);
}

bool find_path(Grid *grid, int x, int y, Path *path) {
    if (x == grid->end.x && y == grid->end.y) {
        path->points[path->size++] = (Point){x, y};
        return true; // destination reached
    }

    if (!is_valid_move(grid, x, y)) return false; // invalid move

    grid->grid[y][x] = 2; // mark as visited
    path->points[path->size++] = (Point){x, y};

    // Explore in all four possible directions
    if (find_path(grid, x + 1, y, path) || 
        find_path(grid, x, y + 1, path) || 
        find_path(grid, x - 1, y, path) || 
        find_path(grid, x, y - 1, path)) {
        return true;
    }

    path->size--; // backtrack
    grid->grid[y][x] = 0; // unmark (backtrack)
    return false;
}

void print_path(Path *path) {
    printf("Path:\n");
    for (int i = 0; i < path->size; i++) {
        printf("(%d, %d) ", path->points[i].x, path->points[i].y);
    }
    printf("\n");
}

int main() {
    Grid grid;
    init_grid(&grid);
    
    Path path;
    path.size = 0;

    if (find_path(&grid, grid.start.x, grid.start.y, &path)) {
        print_path(&path);
    } else {
        printf("No path found.\n");
    }

    return 0;
}