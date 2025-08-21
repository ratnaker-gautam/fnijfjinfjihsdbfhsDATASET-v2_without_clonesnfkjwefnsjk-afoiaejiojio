//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Constants
#define WIDTH 50
#define HEIGHT 20

// Maze structure
typedef struct maze {
    int width;
    int height;
    int **cells;
} maze;

// Function to create a new maze
maze *create_maze(int width, int height) {
    // Allocate memory for the maze
    maze *m = malloc(sizeof(maze));
    m->width = width;
    m->height = height;
    m->cells = malloc(height * sizeof(int *));
    for (int i = 0; i < height; i++) {
        m->cells[i] = malloc(width * sizeof(int));
    }

    // Initialize the maze cells to 0
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            m->cells[i][j] = 0;
        }
    }

    // Create the maze recursively
    create_maze_recursive(m, 0, 0);

    return m;
}

// Function to create a maze recursively
void create_maze_recursive(maze *m, int x, int y) {
    // Mark the current cell as visited
    m->cells[y][x] = 1;

    // Get a list of unvisited neighbors
    int neighbors[4];
    int num_neighbors = 0;
    if (x > 0 && m->cells[y][x - 1] == 0) {
        neighbors[num_neighbors++] = 'W';
    }
    if (y > 0 && m->cells[y - 1][x] == 0) {
        neighbors[num_neighbors++] = 'N';
    }
    if (x < m->width - 1 && m->cells[y][x + 1] == 0) {
        neighbors[num_neighbors++] = 'E';
    }
    if (y < m->height - 1 && m->cells[y + 1][x] == 0) {
        neighbors[num_neighbors++] = 'S';
    }

    // Randomly select a neighbor and recurse
    if (num_neighbors > 0) {
        int choice = rand() % num_neighbors;
        switch (neighbors[choice]) {
            case 'N':
                create_maze_recursive(m, x, y - 1);
                m->cells[y][x] |= 2;
                m->cells[y - 1][x] |= 8;
                break;
            case 'S':
                create_maze_recursive(m, x, y + 1);
                m->cells[y][x] |= 8;
                m->cells[y + 1][x] |= 2;
                break;
            case 'E':
                create_maze_recursive(m, x + 1, y);
                m->cells[y][x] |= 4;
                m->cells[y][x + 1] |= 1;
                break;
            case 'W':
                create_maze_recursive(m, x - 1, y);
                m->cells[y][x] |= 1;
                m->cells[y][x - 1] |= 4;
                break;
        }
    }
}

// Function to print a maze
void print_maze(maze *m) {
    for (int i = 0; i < m->height; i++) {
        for (int j = 0; j < m->width; j++) {
            if (m->cells[i][j] & 1) {
                printf("|");
            } else {
                printf(" ");
            }
            if (m->cells[i][j] & 2) {
                printf("_");
            } else {
                printf(" ");
            }
        }
        printf("|\n");
    }
}

// Function to free a maze
void free_maze(maze *m) {
    for (int i = 0; i < m->height; i++) {
        free(m->cells[i]);
    }
    free(m->cells);
    free(m);
}

// Main function
int main() {
    // Create a new maze
    maze *m = create_maze(WIDTH, HEIGHT);

    // Print the maze
    print_maze(m);

    // Free the maze
    free_maze(m);

    return 0;
}