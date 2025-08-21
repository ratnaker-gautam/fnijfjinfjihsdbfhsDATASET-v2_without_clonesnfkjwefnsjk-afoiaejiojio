//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: happy
#include <stdio.h>

// Define the maze dimensions
#define MAZE_WIDTH 10
#define MAZE_HEIGHT 10

// Define the maze walls
#define WALL_NORTH 1 << 0
#define WALL_EAST 1 << 1
#define WALL_SOUTH 1 << 2
#define WALL_WEST 1 << 3

// Define the maze directions
#define NORTH 0
#define EAST 1
#define SOUTH 2
#define WEST 3

// Define the maze cell
typedef struct {
    unsigned char walls; // The walls of the cell
    unsigned char visited; // Whether the cell has been visited
} cell_t;

// Define the maze
cell_t maze[MAZE_WIDTH][MAZE_HEIGHT];

// Initialize the maze
void init_maze() {
    // Set all cells to have all walls
    for (int x = 0; x < MAZE_WIDTH; x++) {
        for (int y = 0; y < MAZE_HEIGHT; y++) {
            maze[x][y].walls = WALL_NORTH | WALL_EAST | WALL_SOUTH | WALL_WEST;
        }
    }

    // Set the starting and ending cells
    maze[0][0].walls &= ~WALL_NORTH;
    maze[MAZE_WIDTH - 1][MAZE_HEIGHT - 1].walls &= ~WALL_SOUTH;
}

// Print the maze
void print_maze() {
    // Print the top border
    printf("╔═══");
    for (int x = 1; x < MAZE_WIDTH; x++) {
        printf("═══");
    }
    printf("══╗\n");

    // Print the maze rows
    for (int y = 0; y < MAZE_HEIGHT; y++) {
        // Print the left border
        printf("║");

        // Print the cells
        for (int x = 0; x < MAZE_WIDTH; x++) {
            // Print the north wall
            if (maze[x][y].walls & WALL_NORTH) {
                printf("   ");
            } else {
                printf(" __");
            }

            // Print the east wall
            if (maze[x][y].walls & WALL_EAST) {
                printf(" ║");
            } else {
                printf("  ");
            }
        }

        printf("║\n");

        // Print the south wall
        printf("╚═══");
        for (int x = 1; x < MAZE_WIDTH; x++) {
            if (maze[x][y].walls & WALL_SOUTH) {
                printf("═══");
            } else {
                printf("___");
            }
        }
        printf("══╝\n");
    }
}

// Find a path through the maze
int find_path(int x, int y) {
    // Check if we have reached the end of the maze
    if (x == MAZE_WIDTH - 1 && y == MAZE_HEIGHT - 1) {
        return 1;
    }

    // Mark the current cell as visited
    maze[x][y].visited = 1;

    // Try all possible directions
    for (int direction = NORTH; direction <= WEST; direction++) {
        // Get the next cell in the given direction
        int next_x = x + (direction == EAST) - (direction == WEST);
        int next_y = y + (direction == SOUTH) - (direction == NORTH);

        // Check if the next cell is valid and not visited
        if (next_x >= 0 && next_x < MAZE_WIDTH && next_y >= 0 && next_y < MAZE_HEIGHT && !maze[next_x][next_y].visited) {
            // Check if there is no wall in the given direction
            if (!(maze[x][y].walls & (1 << direction))) {
                // Recursively find a path from the next cell
                if (find_path(next_x, next_y)) {
                    return 1;
                }
            }
        }
    }

    // No path was found from this cell
    return 0;
}

// Solve the maze
int solve_maze() {
    // Find a path from the starting cell
    if (find_path(0, 0)) {
        return 1;
    }

    return 0;
}

int main() {
    // Initialize the maze
    init_maze();

    // Print the maze
    print_maze();

    // Solve the maze
    if (solve_maze()) {
        printf("Maze solved!\n");
    } else {
        printf("No solution found.\n");
    }

    return 0;
}