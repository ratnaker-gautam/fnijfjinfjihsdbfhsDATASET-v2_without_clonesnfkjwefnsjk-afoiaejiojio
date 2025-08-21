//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 50

// Structure to store a cell in the maze
typedef struct {
    int x, y;
    int visited;
    int north, east, south, west;
} Cell;

// Structure to store the maze
typedef struct {
    Cell cells[WIDTH][HEIGHT];
    int width, height;
} Maze;

// Function to create a new maze
Maze* create_maze(int width, int height) {
    Maze* maze = malloc(sizeof(Maze));
    maze->width = width;
    maze->height = height;

    // Initialize all cells to unvisited
    for (int x = 0; x < width; x++) {
        for (int y = 0; y < height; y++) {
            maze->cells[x][y].x = x;
            maze->cells[x][y].y = y;
            maze->cells[x][y].visited = 0;
            maze->cells[x][y].north = 1;
            maze->cells[x][y].east = 1;
            maze->cells[x][y].south = 1;
            maze->cells[x][y].west = 1;
        }
    }

    // Create the maze by recursively visiting cells
    visit_cell(maze, maze->cells[0][0]);

    return maze;
}

// Function to visit a cell in the maze
void visit_cell(Maze* maze, Cell* cell) {
    // Mark the cell as visited
    cell->visited = 1;

    // Get a list of unvisited neighbors
    Cell* neighbors[4];
    int num_neighbors = 0;
    if (cell->x > 0 && !maze->cells[cell->x - 1][cell->y].visited) {
        neighbors[num_neighbors++] = &maze->cells[cell->x - 1][cell->y];
    }
    if (cell->y > 0 && !maze->cells[cell->x][cell->y - 1].visited) {
        neighbors[num_neighbors++] = &maze->cells[cell->x][cell->y - 1];
    }
    if (cell->x < maze->width - 1 && !maze->cells[cell->x + 1][cell->y].visited) {
        neighbors[num_neighbors++] = &maze->cells[cell->x + 1][cell->y];
    }
    if (cell->y < maze->height - 1 && !maze->cells[cell->x][cell->y + 1].visited) {
        neighbors[num_neighbors++] = &maze->cells[cell->x][cell->y + 1];
    }

    // If there are any unvisited neighbors, randomly choose one and visit it
    if (num_neighbors > 0) {
        int index = rand() % num_neighbors;
        visit_cell(maze, neighbors[index]);
    }
}

// Function to print the maze
void print_maze(Maze* maze) {
    for (int y = 0; y < maze->height; y++) {
        for (int x = 0; x < maze->width; x++) {
            Cell* cell = &maze->cells[x][y];
            printf("+");
            if (cell->north) {
                printf("--");
            } else {
                printf("  ");
            }
        }
        printf("+\n");
        for (int x = 0; x < maze->width; x++) {
            Cell* cell = &maze->cells[x][y];
            if (cell->west) {
                printf("|  ");
            } else {
                printf("   ");
            }
        }
        printf("|\n");
    }
    for (int x = 0; x < maze->width; x++) {
        printf("+--");
    }
    printf("+\n");
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create a new maze
    Maze* maze = create_maze(WIDTH, HEIGHT);

    // Print the maze
    print_maze(maze);

    // Free the maze
    free(maze);

    return 0;
}