//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAZE_WIDTH 50
#define MAZE_HEIGHT 50

// Function to generate a random number between 0 and n-1
int random_int(int n) {
    return rand() % n;
}

// Function to print the maze
void print_maze(int maze[MAZE_HEIGHT][MAZE_WIDTH]) {
    for (int i = 0; i < MAZE_HEIGHT; i++) {
        for (int j = 0; j < MAZE_WIDTH; j++) {
            printf("%d ", maze[i][j]);
        }
        printf("\n");
    }
}

// Function to generate the maze using a decentralized approach
void generate_maze(int maze[MAZE_HEIGHT][MAZE_WIDTH]) {
    // Initialize the maze with all walls
    for (int i = 0; i < MAZE_HEIGHT; i++) {
        for (int j = 0; j < MAZE_WIDTH; j++) {
            maze[i][j] = 1;
        }
    }

    // Set the starting point to the top-left corner
    int x = 0;
    int y = 0;

    // Create a stack to store the cells that have been visited
    int stack[MAZE_HEIGHT * MAZE_WIDTH][2];
    int top = 0;

    // While the stack is not empty, keep generating the maze
    while (top > 0) {
        // Pop the top cell from the stack
        x = stack[top][0];
        y = stack[top][1];
        top--;

        // Mark the current cell as visited
        maze[y][x] = 0;

        // Get a list of all the unvisited neighbors of the current cell
        int neighbors[4][2] = {{x, y - 1}, {x, y + 1}, {x - 1, y}, {x + 1, y}};
        int num_neighbors = 0;
        for (int i = 0; i < 4; i++) {
            int nx = neighbors[i][0];
            int ny = neighbors[i][1];
            if (nx >= 0 && nx < MAZE_WIDTH && ny >= 0 && ny < MAZE_HEIGHT && maze[ny][nx] == 1) {
                num_neighbors++;
            }
        }

        // If the current cell has more than two unvisited neighbors, push it back onto the stack
        if (num_neighbors > 2) {
            top++;
            stack[top][0] = x;
            stack[top][1] = y;
        }

        // Choose a random unvisited neighbor and move to it
        int direction = random_int(num_neighbors);
        for (int i = 0; i < 4; i++) {
            int nx = neighbors[i][0];
            int ny = neighbors[i][1];
            if (nx >= 0 && nx < MAZE_WIDTH && ny >= 0 && ny < MAZE_HEIGHT && maze[ny][nx] == 1) {
                if (direction == 0) {
                    maze[y][x] = 0;
                    maze[ny][nx] = 0;
                    x = nx;
                    y = ny;
                    break;
                }
                direction--;
            }
        }
    }
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create the maze
    int maze[MAZE_HEIGHT][MAZE_WIDTH];
    generate_maze(maze);

    // Print the maze
    print_maze(maze);

    return 0;
}