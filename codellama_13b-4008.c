//Code Llama-13B DATASET v1.0 Category: Procedurally Generated Maze ; Style: synchronous
/*
 * maze.c
 *
 * Generates a procedurally generated maze using a synchronous style.
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 10
#define N_CELLS (WIDTH * HEIGHT)

// Struct to represent a cell in the maze
typedef struct {
    int x;
    int y;
    int visited;
} Cell;

// Struct to represent a maze
typedef struct {
    Cell cells[N_CELLS];
    int width;
    int height;
    int n_cells;
} Maze;

// Function to initialize a maze
Maze init_maze(int width, int height) {
    Maze maze;
    maze.width = width;
    maze.height = height;
    maze.n_cells = width * height;

    // Initialize cells
    for (int i = 0; i < maze.n_cells; i++) {
        maze.cells[i].x = i % width;
        maze.cells[i].y = i / width;
        maze.cells[i].visited = 0;
    }

    return maze;
}

// Function to generate a maze using a synchronous style
Maze generate_maze(Maze maze) {
    // Set the first cell as the current cell
    Cell current_cell = maze.cells[0];
    current_cell.visited = 1;

    // Loop until all cells are visited
    while (1) {
        // Get a random neighbor cell
        int neighbor_cell_index = rand() % maze.n_cells;
        Cell neighbor_cell = maze.cells[neighbor_cell_index];

        // Check if the neighbor cell is valid
        if (neighbor_cell.visited == 0 &&
            neighbor_cell.x >= 0 &&
            neighbor_cell.x < maze.width &&
            neighbor_cell.y >= 0 &&
            neighbor_cell.y < maze.height) {
            // Mark the neighbor cell as visited
            neighbor_cell.visited = 1;

            // Create a passage between the current cell and the neighbor cell
            if (current_cell.x < neighbor_cell.x) {
                // Create a passage to the right
                maze.cells[current_cell.y * maze.width + current_cell.x + 1].visited = 1;
            } else if (current_cell.x > neighbor_cell.x) {
                // Create a passage to the left
                maze.cells[current_cell.y * maze.width + current_cell.x - 1].visited = 1;
            } else if (current_cell.y < neighbor_cell.y) {
                // Create a passage down
                maze.cells[(current_cell.y + 1) * maze.width + current_cell.x].visited = 1;
            } else if (current_cell.y > neighbor_cell.y) {
                // Create a passage up
                maze.cells[(current_cell.y - 1) * maze.width + current_cell.x].visited = 1;
            }

            // Set the neighbor cell as the current cell
            current_cell = neighbor_cell;
        }

        // Check if all cells are visited
        int visited_cells = 0;
        for (int i = 0; i < maze.n_cells; i++) {
            if (maze.cells[i].visited == 1) {
                visited_cells++;
            }
        }
        if (visited_cells == maze.n_cells) {
            break;
        }
    }

    return maze;
}

int main() {
    // Set the random seed
    srand(time(NULL));

    // Initialize the maze
    Maze maze = init_maze(WIDTH, HEIGHT);

    // Generate the maze
    maze = generate_maze(maze);

    // Print the maze
    for (int y = 0; y < maze.height; y++) {
        for (int x = 0; x < maze.width; x++) {
            Cell cell = maze.cells[y * maze.width + x];
            if (cell.visited == 0) {
                printf(" ");
            } else {
                printf("#");
            }
        }
        printf("\n");
    }

    return 0;
}