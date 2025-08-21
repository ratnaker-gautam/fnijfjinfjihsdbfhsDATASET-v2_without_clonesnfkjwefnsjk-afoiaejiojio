//Code Llama-13B DATASET v1.0 Category: Procedurally Generated Maze ; Style: systematic
// Generate a maze using a systematic algorithm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 10 // number of rows
#define M 10 // number of columns
#define P 0.5 // probability of a cell being a wall

int maze[N][M]; // 2D array to store the maze

void generate_maze(int maze[N][M]) {
    // Initialize the maze with all walls
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            maze[i][j] = 1;
        }
    }

    // Start from the top-left cell and explore the maze
    int i = 0;
    int j = 0;
    maze[i][j] = 0; // mark the starting cell as a path

    while (i < N && j < M) {
        // Choose a random direction to move
        int direction = rand() % 4; // 0: right, 1: down, 2: left, 3: up

        // Check if the chosen direction is valid
        if (direction == 0 && j + 1 < M) { // move right
            if (maze[i][j + 1] == 0) { // check if the cell to the right is a path
                maze[i][j] = 0; // mark the current cell as a path
                j++; // move to the next cell
            }
        } else if (direction == 1 && i + 1 < N) { // move down
            if (maze[i + 1][j] == 0) { // check if the cell below is a path
                maze[i][j] = 0; // mark the current cell as a path
                i++; // move to the next cell
            }
        } else if (direction == 2 && j - 1 >= 0) { // move left
            if (maze[i][j - 1] == 0) { // check if the cell to the left is a path
                maze[i][j] = 0; // mark the current cell as a path
                j--; // move to the next cell
            }
        } else if (direction == 3 && i - 1 >= 0) { // move up
            if (maze[i - 1][j] == 0) { // check if the cell above is a path
                maze[i][j] = 0; // mark the current cell as a path
                i--; // move to the next cell
            }
        }

        // Check if the maze is fully generated
        int fully_generated = 1;
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < M; j++) {
                if (maze[i][j] == 1) { // if there is still a wall, the maze is not fully generated
                    fully_generated = 0;
                    break;
                }
            }
            if (fully_generated == 0) {
                break;
            }
        }
        if (fully_generated == 1) { // if the maze is fully generated, break the loop
            break;
        }
    }
}

int main() {
    srand(time(NULL)); // initialize random seed
    generate_maze(maze); // generate the maze

    // Print the maze
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            if (maze[i][j] == 0) { // if the cell is a path
                printf(" "); // print a space
            } else { // if the cell is a wall
                printf("#"); // print a hash
            }
        }
        printf("\n"); // print a newline
    }

    return 0;
}