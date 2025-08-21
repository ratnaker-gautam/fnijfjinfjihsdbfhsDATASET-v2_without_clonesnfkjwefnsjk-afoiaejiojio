//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maze dimensions
#define WIDTH 50
#define HEIGHT 50

// Define the possible directions
#define NORTH 0
#define EAST 1
#define SOUTH 2
#define WEST 3

// Define the maze data structure
typedef struct maze_cell {
    int visited;
    int walls[4];
} maze_cell;

// Define the maze data structure
typedef struct maze {
    maze_cell cells[HEIGHT][WIDTH];
} maze;

// Initialize the maze
void init_maze(maze *m) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            m->cells[i][j].visited = 0;
            for (int k = 0; k < 4; k++) {
                m->cells[i][j].walls[k] = 1;
            }
        }
    }
}

// Print the maze
void print_maze(maze *m) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (m->cells[i][j].visited) {
                printf(" ");
            } else {
                printf("#");
            }
        }
        printf("\n");
    }
}

// Generate a random maze
void generate_maze(maze *m) {
    // Seed the random number generator
    srand(time(NULL));

    // Start at a random cell
    int x = rand() % WIDTH;
    int y = rand() % HEIGHT;

    // Mark the current cell as visited
    m->cells[y][x].visited = 1;

    // Repeat until all cells have been visited
    while (1) {
        // Get a list of unvisited neighbors
        int neighbors[4];
        int num_neighbors = 0;
        if (y > 0 && !m->cells[y - 1][x].visited) {
            neighbors[num_neighbors++] = NORTH;
        }
        if (x < WIDTH - 1 && !m->cells[y][x + 1].visited) {
            neighbors[num_neighbors++] = EAST;
        }
        if (y < HEIGHT - 1 && !m->cells[y + 1][x].visited) {
            neighbors[num_neighbors++] = SOUTH;
        }
        if (x > 0 && !m->cells[y][x - 1].visited) {
            neighbors[num_neighbors++] = WEST;
        }

        // If there are no unvisited neighbors, then we are done
        if (num_neighbors == 0) {
            break;
        }

        // Choose a random neighbor
        int neighbor = neighbors[rand() % num_neighbors];

        // Remove the wall between the current cell and the neighbor
        switch (neighbor) {
            case NORTH:
                m->cells[y][x].walls[NORTH] = 0;
                m->cells[y - 1][x].walls[SOUTH] = 0;
                break;
            case EAST:
                m->cells[y][x].walls[EAST] = 0;
                m->cells[y][x + 1].walls[WEST] = 0;
                break;
            case SOUTH:
                m->cells[y][x].walls[SOUTH] = 0;
                m->cells[y + 1][x].walls[NORTH] = 0;
                break;
            case WEST:
                m->cells[y][x].walls[WEST] = 0;
                m->cells[y][x - 1].walls[EAST] = 0;
                break;
        }

        // Move to the neighbor
        switch (neighbor) {
            case NORTH:
                y--;
                break;
            case EAST:
                x++;
                break;
            case SOUTH:
                y++;
                break;
            case WEST:
                x--;
                break;
        }

        // Mark the current cell as visited
        m->cells[y][x].visited = 1;
    }
}

// Solve the maze
int solve_maze(maze *m, int x, int y) {
    // If we have reached the goal, then return true
    if (x == WIDTH - 1 && y == HEIGHT - 1) {
        return 1;
    }

    // Mark the current cell as visited
    m->cells[y][x].visited = 1;

    // Try all possible moves
    int success = 0;
    if (m->cells[y][x].walls[NORTH] == 0 && solve_maze(m, x, y - 1)) {
        success = 1;
    }
    if (m->cells[y][x].walls[EAST] == 0 && solve_maze(m, x + 1, y)) {
        success = 1;
    }
    if (m->cells[y][x].walls[SOUTH] == 0 && solve_maze(m, x, y + 1)) {
        success = 1;
    }
    if (m->cells[y][x].walls[WEST] == 0 && solve_maze(m, x - 1, y)) {
        success = 1;
    }

    // If no moves were successful, then backtrack
    if (!success) {
        m->cells[y][x].visited = 0;
    }

    return success;
}

// Main function
int main() {
    // Create a new maze
    maze m;

    // Initialize the maze
    init_maze(&m);

    // Generate the maze
    generate_maze(&m);

    // Print the maze
    print_maze(&m);

    // Solve the maze
    if (solve_maze(&m, 0, 0)) {
        printf("Solved!\n");
    } else {
        printf("No solution!\n");
    }

    return 0;
}