//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define ROW 9
#define COL 10

// A structure to represent a cell in the grid
typedef struct {
    int x; // x-coordinate
    int y; // y-coordinate
} Cell;

// Directions for moving in the grid (right, down, left, up)
int row_direction[] = {0, 1, 0, -1};
int col_direction[] = {1, 0, -1, 0};

// A utility function to check if the cell is within the grid boundaries
bool is_valid(int x, int y, int grid[ROW][COL], bool visited[ROW][COL]) {
    return (x >= 0) && (x < ROW) && (y >= 0) && (y < COL) && (grid[x][y] == 0 && !visited[x][y]);
}

// A utility function to print the path taken
void print_path(Cell path[], int path_length) {
    printf("Path found:\n");
    for (int i = 0; i < path_length; i++) {
        printf("(%d, %d) ", path[i].x, path[i].y);
    }
    printf("\n");
}

// A recursive utility function to find the path using backtracking
bool find_path(int grid[ROW][COL], Cell start, Cell end, bool visited[ROW][COL], Cell path[], int path_length) {
    if (start.x == end.x && start.y == end.y) {
        path[path_length] = end;
        print_path(path, path_length + 1);
        return true;
    }

    visited[start.x][start.y] = true;  // mark the cell as visited

    for (int i = 0; i < 4; i++) {
        int new_x = start.x + row_direction[i];
        int new_y = start.y + col_direction[i];

        if (is_valid(new_x, new_y, grid, visited)) {
            path[path_length] = (Cell){start.x, start.y}; // store the path
            if (find_path(grid, (Cell){new_x, new_y}, end, visited, path, path_length + 1)) {
                return true; // path found
            }
        }
    }

    visited[start.x][start.y] = false; // backtrack
    return false; // no path found
}

int main() {
    // Create a grid and initialize it
    int grid[ROW][COL] = {
        {0, 0, 0, 0, 0, 0, 0, 1, 1, 0},
        {0, 1, 0, 1, 0, 0, 0, 1, 0, 0},
        {0, 1, 0, 0, 0, 1, 1, 1, 0, 0},
        {0, 0, 0, 1, 0, 0, 0, 1, 0, 0},
        {1, 1, 0, 1, 1, 0, 1, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 1, 1, 1, 1, 0, 0, 0, 0, 0}
    };

    // Define start and end points
    Cell start = {0, 0}; // Starting cell
    Cell end = {8, 9};   // Destination cell

    // Check if the start and end cells are valid
    if (grid[start.x][start.y] == 1 || grid[end.x][end.y] == 1) {
        printf("Start or end cell is blocked!\n");
        return -1;
    }

    // Initialize the visited array
    bool visited[ROW][COL] = {false};

    // Initialize path array
    Cell path[ROW * COL];

    // Find the path
    if (!find_path(grid, start, end, visited, path, 0)) {
        printf("No path found from start to end!\n");
    }

    return 0;
}