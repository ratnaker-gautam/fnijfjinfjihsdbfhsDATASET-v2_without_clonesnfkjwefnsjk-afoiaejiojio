//Falcon2-11B DATASET v1.0 Category: Procedurally Generated Maze ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Structure to represent a cell in the maze
typedef struct {
    bool is_wall;
    struct cell* neighbor;
} cell;

// Function to generate a random number between min and max
int rand_num(int min, int max) {
    return (rand() % (max - min + 1)) + min;
}

// Function to generate a random maze
void generate_maze(cell** maze, int maze_size) {
    // Initialize all cells as empty
    for (int i = 0; i < maze_size; i++) {
        maze[i][0] = (cell){.is_wall = false,.neighbor = NULL };
        maze[i][maze_size - 1] = (cell){.is_wall = false,.neighbor = NULL };
    }

    // Start with a random cell and mark all of its neighbors as walls
    int start_cell = rand_num(0, maze_size - 1);
    maze[start_cell][0].is_wall = true;
    maze[start_cell][maze_size - 1].is_wall = true;

    // Recursively mark all other cells as empty
    generate_maze_recursive(maze, start_cell, maze_size);
}

// Recursive function to generate the maze
void generate_maze_recursive(cell** maze, int start_cell, int maze_size) {
    // Base case: if we've reached the end of the maze, mark all remaining cells as empty
    if (start_cell == maze_size - 1) {
        for (int i = 0; i < maze_size; i++) {
            maze[i][maze_size - 1].is_wall = false;
        }
        return;
    }

    // Get the current cell and its neighbors
    cell* current_cell = &maze[start_cell][start_cell];
    cell* neighbor = current_cell->neighbor;

    // If the neighbor is a wall, skip it
    while (neighbor->is_wall) {
        neighbor = neighbor->neighbor;
        if (neighbor == NULL) {
            // If we've reached the end of the maze, mark all remaining cells as empty
            generate_maze_recursive(maze, start_cell, maze_size);
            return;
        }
    }

    // Mark the neighbor as a wall and move to the next cell
    current_cell->neighbor = neighbor;
    current_cell->is_wall = true;
    generate_maze_recursive(maze, start_cell + 1, maze_size);
    generate_maze_recursive(maze, start_cell - 1, maze_size);
}

int main() {
    int maze_size = 20;
    cell** maze = malloc(maze_size * sizeof(cell*));
    for (int i = 0; i < maze_size; i++) {
        maze[i] = malloc(maze_size * sizeof(cell));
    }

    generate_maze(maze, maze_size);

    for (int i = 0; i < maze_size; i++) {
        for (int j = 0; j < maze_size; j++) {
            if (maze[i][j].is_wall) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }

    for (int i = 0; i < maze_size; i++) {
        free(maze[i]);
    }
    free(maze);

    return 0;
}