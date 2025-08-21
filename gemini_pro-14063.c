//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 100
#define HEIGHT 100

// The maze is represented as a 2D array of cells.
// Each cell can be either a wall or a path.
char maze[WIDTH][HEIGHT];

// The player's position in the maze.
int player_x, player_y;

// The goal's position in the maze.
int goal_x, goal_y;

// A stack of cells that have been visited but not yet explored.
typedef struct Cell {
    int x;
    int y;
} Cell;

Cell stack[WIDTH * HEIGHT];
int stack_top = 0;

// A function to initialize the maze.
void init_maze() {
    // Set all cells to walls.
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            maze[i][j] = '#';
        }
    }

    // Create the player's starting position.
    player_x = 0;
    player_y = 0;

    // Create the goal's position.
    goal_x = WIDTH - 1;
    goal_y = HEIGHT - 1;

    // Push the player's starting position onto the stack.
    stack[stack_top++] = (Cell) {player_x, player_y};
}

// A function to generate a maze using Depth-First Search.
void generate_maze() {
    // While the stack is not empty, continue exploring the maze.
    while (stack_top > 0) {
        // Pop the current cell from the stack.
        Cell current = stack[--stack_top];

        // Mark the current cell as a path.
        maze[current.x][current.y] = ' ';

        // Get a list of all the neighbors of the current cell.
        Cell neighbors[4];
        int num_neighbors = 0;
        if (current.x > 0) {
            neighbors[num_neighbors++] = (Cell) {current.x - 1, current.y};
        }
        if (current.y > 0) {
            neighbors[num_neighbors++] = (Cell) {current.x, current.y - 1};
        }
        if (current.x < WIDTH - 1) {
            neighbors[num_neighbors++] = (Cell) {current.x + 1, current.y};
        }
        if (current.y < HEIGHT - 1) {
            neighbors[num_neighbors++] = (Cell) {current.x, current.y + 1};
        }

        // Shuffle the list of neighbors.
        for (int i = 0; i < num_neighbors; i++) {
            int j = rand() % num_neighbors;
            Cell temp = neighbors[i];
            neighbors[i] = neighbors[j];
            neighbors[j] = temp;
        }

        // Try to visit each neighbor.
        for (int i = 0; i < num_neighbors; i++) {
            Cell neighbor = neighbors[i];

            // If the neighbor is a wall, push it onto the stack.
            if (maze[neighbor.x][neighbor.y] == '#') {
                stack[stack_top++] = neighbor;
            }
        }
    }
}

// A function to print the maze.
void print_maze() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

// A function to solve the maze using Depth-First Search.
int solve_maze() {
    // A stack of cells that have been visited but not yet explored.
    typedef struct Cell {
        int x;
        int y;
    } Cell;

    Cell stack[WIDTH * HEIGHT];
    int stack_top = 0;

    // Push the player's starting position onto the stack.
    stack[stack_top++] = (Cell) {player_x, player_y};

    // While the stack is not empty, continue exploring the maze.
    while (stack_top > 0) {
        // Pop the current cell from the stack.
        Cell current = stack[--stack_top];

        // If the current cell is the goal, return true.
        if (current.x == goal_x && current.y == goal_y) {
            return 1;
        }

        // Mark the current cell as visited.
        maze[current.x][current.y] = 'V';

        // Get a list of all the neighbors of the current cell.
        Cell neighbors[4];
        int num_neighbors = 0;
        if (current.x > 0) {
            neighbors[num_neighbors++] = (Cell) {current.x - 1, current.y};
        }
        if (current.y > 0) {
            neighbors[num_neighbors++] = (Cell) {current.x, current.y - 1};
        }
        if (current.x < WIDTH - 1) {
            neighbors[num_neighbors++] = (Cell) {current.x + 1, current.y};
        }
        if (current.y < HEIGHT - 1) {
            neighbors[num_neighbors++] = (Cell) {current.x, current.y + 1};
        }

        // Shuffle the list of neighbors.
        for (int i = 0; i < num_neighbors; i++) {
            int j = rand() % num_neighbors;
            Cell temp = neighbors[i];
            neighbors[i] = neighbors[j];
            neighbors[j] = temp;
        }

        // Try to visit each neighbor.
        for (int i = 0; i < num_neighbors; i++) {
            Cell neighbor = neighbors[i];

            // If the neighbor is a path, push it onto the stack.
            if (maze[neighbor.x][neighbor.y] == ' ') {
                stack[stack_top++] = neighbor;
            }
        }
    }

    // If the stack is empty, return false.
    return 0;
}

int main() {
    // Initialize the random number generator.
    srand(time(NULL));

    // Initialize the maze.
    init_maze();

    // Generate the maze.
    generate_maze();

    // Print the maze.
    print_maze();

    // Solve the maze.
    int solved = solve_maze();

    // Print whether or not the maze was solved.
    if (solved) {
        printf("Solved!\n");
    } else {
        printf("Not solved.\n");
    }

    return 0;
}