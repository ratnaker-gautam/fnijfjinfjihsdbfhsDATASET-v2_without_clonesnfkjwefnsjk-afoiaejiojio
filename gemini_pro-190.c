//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAZE_SIZE 15

// Cell values
#define CELL_EMPTY 0
#define CELL_WALL 1

// Direction values
#define DIR_UP 0
#define DIR_RIGHT 1
#define DIR_DOWN 2
#define DIR_LEFT 3

// Maze data structure
typedef struct {
    int width;
    int height;
    int cells[MAZE_SIZE][MAZE_SIZE];
} Maze;

// Function to initialize the maze
void init_maze(Maze *maze) {
    // Set all cells to walls
    for (int i = 0; i < maze->height; i++) {
        for (int j = 0; j < maze->width; j++) {
            maze->cells[i][j] = CELL_WALL;
        }
    }

    // Create a border of walls around the maze
    for (int i = 0; i < maze->height; i++) {
        maze->cells[i][0] = CELL_WALL;
        maze->cells[i][maze->width - 1] = CELL_WALL;
    }
    for (int j = 0; j < maze->width; j++) {
        maze->cells[0][j] = CELL_WALL;
        maze->cells[maze->height - 1][j] = CELL_WALL;
    }
}

// Function to generate a maze using the recursive backtracking algorithm
void generate_maze(Maze *maze) {
    // Initialize the stack
    int stack[MAZE_SIZE * MAZE_SIZE][2];
    int stack_size = 0;

    // Choose a random starting cell
    int x = rand() % (maze->width - 2) + 1;
    int y = rand() % (maze->height - 2) + 1;

    // Mark the current cell as visited and push it onto the stack
    maze->cells[y][x] = CELL_EMPTY;
    stack[stack_size][0] = x;
    stack[stack_size][1] = y;
    stack_size++;

    // While the stack is not empty
    while (stack_size > 0) {
        // Pop the top cell from the stack
        x = stack[stack_size - 1][0];
        y = stack[stack_size - 1][1];
        stack_size--;

        // Shuffle the direction array
        int directions[4] = {DIR_UP, DIR_RIGHT, DIR_DOWN, DIR_LEFT};
        for (int i = 0; i < 4; i++) {
            int j = rand() % 4;
            int tmp = directions[i];
            directions[i] = directions[j];
            directions[j] = tmp;
        }

        // Try each direction in the shuffled order
        for (int i = 0; i < 4; i++) {
            int next_x = x;
            int next_y = y;

            // Get the next cell in the current direction
            switch (directions[i]) {
                case DIR_UP:
                    next_y--;
                    break;
                case DIR_RIGHT:
                    next_x++;
                    break;
                case DIR_DOWN:
                    next_y++;
                    break;
                case DIR_LEFT:
                    next_x--;
                    break;
            }

            // Check if the next cell is within the maze and is empty
            if (next_x >= 1 && next_x < maze->width - 1 && next_y >= 1 && next_y < maze->height - 1 && maze->cells[next_y][next_x] == CELL_WALL) {
                // Mark the next cell as visited and push it onto the stack
                maze->cells[next_y][next_x] = CELL_EMPTY;
                stack[stack_size][0] = next_x;
                stack[stack_size][1] = next_y;
                stack_size++;

                // Break out of the loop to try the next direction
                break;
            }
        }
    }
}

// Function to print the maze to the console
void print_maze(Maze *maze) {
    for (int i = 0; i < maze->height; i++) {
        for (int j = 0; j < maze->width; j++) {
            if (maze->cells[i][j] == CELL_WALL) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create a maze
    Maze maze;
    maze.width = MAZE_SIZE;
    maze.height = MAZE_SIZE;
    init_maze(&maze);
    generate_maze(&maze);

    // Print the maze to the console
    print_maze(&maze);

    return 0;
}