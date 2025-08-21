//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Structure to represent a cell in the maze
typedef struct Cell {
    int x;
    int y;
    bool visited;
} Cell;

// Function to check if a cell is valid (within the maze and not visited)
bool is_valid(Cell *cell, int maze[][10], int n, int m) {
    return (cell->x >= 0 && cell->x < n && cell->y >= 0 && cell->y < m && !maze[cell->x][cell->y]);
}

// Function to find the path from the start cell to the end cell in the maze using recursion
void find_path(Cell *current, Cell *end, int maze[][10], int n, int m, Cell *path[], int *path_size) {
    // Check if the current cell is the end cell
    if (current->x == end->x && current->y == end->y) {
        // Add the current cell to the path
        path[*path_size] = current;
        *path_size += 1;
        return;
    }

    // Mark the current cell as visited
    maze[current->x][current->y] = 1;

    // Explore the four adjacent cells in the following order: right, down, left, up
    Cell *adjacent_cells[] = {
        &(Cell){ .x = current->x + 1, .y = current->y },
        &(Cell){ .x = current->x, .y = current->y + 1 },
        &(Cell){ .x = current->x - 1, .y = current->y },
        &(Cell){ .x = current->x, .y = current->y - 1 },
    };

    for (int i = 0; i < 4; i++) {
        // Check if the adjacent cell is valid
        if (is_valid(adjacent_cells[i], maze, n, m)) {
            // Recursively explore the adjacent cell
            find_path(adjacent_cells[i], end, maze, n, m, path, path_size);

            // If a path was found, return it
            if (*path_size > 0) {
                return;
            }
        }
    }

    // Unmark the current cell as visited
    maze[current->x][current->y] = 0;
}

// Function to print the path from the start cell to the end cell
void print_path(Cell *path[], int path_size) {
    printf("Path:\n");
    for (int i = 0; i < path_size; i++) {
        printf("(%d, %d)\n", path[i]->x, path[i]->y);
    }
}

// Main function
int main() {
    // Define the maze
    int maze[10][10] = {
        { 0, 0, 1, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 1, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    };

    // Define the start and end cells
    Cell start = { .x = 0, .y = 0 };
    Cell end = { .x = 9, .y = 9 };

    // Find the path from the start cell to the end cell
    Cell *path[100];
    int path_size = 0;
    find_path(&start, &end, maze, 10, 10, path, &path_size);

    // Print the path
    print_path(path, path_size);

    return 0;
}