//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the size of the maze
#define MAZE_WIDTH 50
#define MAZE_HEIGHT 50

// Define the possible directions for movement
typedef enum {
    NORTH,
    EAST,
    SOUTH,
    WEST
} direction_t;

// Define the structure of a cell in the maze
typedef struct {
    int visited;
    int walls[4]; // 0 = no wall, 1 = wall
} cell_t;

// Define the structure of the maze
typedef struct {
    cell_t cells[MAZE_WIDTH][MAZE_HEIGHT];
} maze_t;

// Function to initialize the maze
void initialize_maze(maze_t *maze) {
    // Set all cells to unvisited and with all walls
    for (int i = 0; i < MAZE_WIDTH; i++) {
        for (int j = 0; j < MAZE_HEIGHT; j++) {
            maze->cells[i][j].visited = 0;
            for (int k = 0; k < 4; k++) {
                maze->cells[i][j].walls[k] = 1;
            }
        }
    }
}

// Function to generate a random direction
direction_t random_direction() {
    return rand() % 4;
}

// Function to knock down a wall between two cells
void knock_down_wall(maze_t *maze, int x1, int y1, int x2, int y2) {
    // Get the direction of the wall
    direction_t direction;
    if (x1 == x2) {
        if (y1 < y2) {
            direction = SOUTH;
        } else {
            direction = NORTH;
        }
    } else {
        if (x1 < x2) {
            direction = EAST;
        } else {
            direction = WEST;
        }
    }

    // Knock down the wall
    maze->cells[x1][y1].walls[direction] = 0;
    maze->cells[x2][y2].walls[(direction + 2) % 4] = 0;
}

// Function to generate the maze recursively
void generate_maze(maze_t *maze, int x, int y) {
    // Mark the current cell as visited
    maze->cells[x][y].visited = 1;

    // While there are unvisited neighbors
    while (1) {
        // Get a random direction
        direction_t direction = random_direction();

        // If the neighbor in the given direction is unvisited
        int x2, y2;
        switch (direction) {
            case NORTH:
                x2 = x;
                y2 = y - 1;
                break;
            case EAST:
                x2 = x + 1;
                y2 = y;
                break;
            case SOUTH:
                x2 = x;
                y2 = y + 1;
                break;
            case WEST:
                x2 = x - 1;
                y2 = y;
                break;
        }
        if (maze->cells[x2][y2].visited == 0) {
            // Knock down the wall between the two cells
            knock_down_wall(maze, x, y, x2, y2);

            // Recursively generate the maze from the neighbor
            generate_maze(maze, x2, y2);
        }

        // If all neighbors are visited, break out of the loop
        int unvisited_neighbors = 0;
        for (int i = 0; i < 4; i++) {
            switch (i) {
                case NORTH:
                    x2 = x;
                    y2 = y - 1;
                    break;
                case EAST:
                    x2 = x + 1;
                    y2 = y;
                    break;
                case SOUTH:
                    x2 = x;
                    y2 = y + 1;
                    break;
                case WEST:
                    x2 = x - 1;
                    y2 = y;
                    break;
            }
            if (maze->cells[x2][y2].visited == 0) {
                unvisited_neighbors++;
            }
        }
        if (unvisited_neighbors == 0) {
            break;
        }
    }
}

// Function to print the maze to the console
void print_maze(maze_t *maze) {
    // Print the top border
    printf("+");
    for (int i = 0; i < MAZE_WIDTH * 2; i++) {
        printf("-");
    }
    printf("+\n");

    // Print the maze
    for (int i = 0; i < MAZE_HEIGHT; i++) {
        // Print the left border
        printf("|");

        // Print the cells
        for (int j = 0; j < MAZE_WIDTH; j++) {
            // Print the top wall
            if (maze->cells[j][i].walls[NORTH] == 1) {
                printf(" _");
            } else {
                printf("  ");
            }

            // Print the right wall
            if (maze->cells[j][i].walls[EAST] == 1) {
                printf("|");
            } else {
                printf(" ");
            }
        }

        // Print the bottom border
        printf("\n");

        // Print the bottom wall
        printf("|");
        for (int j = 0; j < MAZE_WIDTH; j++) {
            // Print the left wall
            if (maze->cells[j][i].walls[WEST] == 1) {
                printf(" _");
            } else {
                printf("  ");
            }

            // Print the bottom wall
            if (maze->cells[j][i].walls[SOUTH] == 1) {
                printf("--");
            } else {
                printf("  ");
            }
        }

        // Print the right border
        printf("|\n");
    }

    // Print the bottom border
    printf("+");
    for (int i = 0; i < MAZE_WIDTH * 2; i++) {
        printf("-");
    }
    printf("+\n");
}

// Function to main
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create the maze
    maze_t maze;

    // Initialize the maze
    initialize_maze(&maze);

    // Generate the maze
    generate_maze(&maze, 0, 0);

    // Print the maze to the console
    print_maze(&maze);

    return 0;
}