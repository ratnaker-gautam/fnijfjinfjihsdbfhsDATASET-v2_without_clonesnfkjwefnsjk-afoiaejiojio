//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Set the maze dimensions
#define WIDTH 25
#define HEIGHT 15

// Define the possible directions for movement
enum Direction {
    NORTH,
    EAST,
    SOUTH,
    WEST
};

// Define the cell types
enum CellType {
    WALL,
    PATH
};

// Define the structure of a cell
typedef struct Cell {
    enum CellType type;
    enum Direction visited;
} Cell;

// Allocate memory for the maze
Cell maze[WIDTH][HEIGHT];

// Initialize the maze
void init_maze() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            maze[i][j].type = WALL;
            maze[i][j].visited = 0;
        }
    }
}

// Generate a random direction
enum Direction random_direction() {
    int num_directions = 4;
    return rand() % num_directions;
}

// Visit a cell and set its visited direction
void visit_cell(int x, int y, enum Direction direction) {
    maze[x][y].visited |= direction;
}

// Check if a cell has been visited in a given direction
int is_visited(int x, int y, enum Direction direction) {
    return maze[x][y].visited & direction;
}

// Check if a cell is a dead end
int is_dead_end(int x, int y) {
    return maze[x][y].visited == 0;
}

// Check if a cell is at the edge of the maze
int is_at_edge(int x, int y) {
    return x == 0 || y == 0 || x == WIDTH - 1 || y == HEIGHT - 1;
}

// Generate a maze using depth-first search
void generate_maze() {
    // Initialize the starting cell
    int x = 0, y = 0;
    visit_cell(x, y, NORTH);

    // Stack to store visited cells
    int stack[WIDTH * HEIGHT];
    int top = 0;
    stack[top++] = x * HEIGHT + y;

    while (top > 0) {
        // Pop the top cell from the stack
        int index = stack[--top];
        x = index / HEIGHT;
        y = index % HEIGHT;

        // Visit the cell in all possible directions
        for (enum Direction direction = NORTH; direction <= WEST; direction++) {
            int next_x = x + (direction % 2) * (direction - 1);
            int next_y = y + (direction / 2) * (2 - direction);

            // Check if the cell is valid and has not been visited
            if (next_x >= 0 && next_x < WIDTH && next_y >= 0 && next_y < HEIGHT && !is_visited(next_x, next_y, direction)) {
                // Visit the cell and push it to the stack
                visit_cell(next_x, next_y, direction);
                stack[top++] = next_x * HEIGHT + next_y;
            }
        }

        // If the cell is a dead end, pop it from the stack
        if (is_dead_end(x, y)) {
            stack[--top];
        }
    }
}

// Print the maze to the console
void print_maze() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            if (maze[i][j].type == WALL) {
                printf("#");
            } else {
                if (is_at_edge(i, j)) {
                    printf(" ");
                } else {
                    printf(".");
                }
            }
        }
        printf("\n");
    }
}

// Main function
int main() {
    srand(time(NULL));
    init_maze();
    generate_maze();
    print_maze();
    return 0;
}