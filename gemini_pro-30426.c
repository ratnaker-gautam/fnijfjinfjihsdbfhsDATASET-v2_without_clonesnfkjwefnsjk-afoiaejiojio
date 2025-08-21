//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAZE_WIDTH 21
#define MAZE_HEIGHT 21

int maze[MAZE_WIDTH][MAZE_HEIGHT];
int visited[MAZE_WIDTH][MAZE_HEIGHT];

void generateMaze() {
    srand(time(NULL));

    // Initialize the maze and visited arrays
    for (int i = 0; i < MAZE_WIDTH; i++) {
        for (int j = 0; j < MAZE_HEIGHT; j++) {
            maze[i][j] = 1;
            visited[i][j] = 0;
        }
    }

    // Start at a random cell
    int x = rand() % MAZE_WIDTH;
    int y = rand() % MAZE_HEIGHT;

    // Set the current cell as visited
    visited[x][y] = 1;

    // While there are still unvisited cells
    while (1) {
        // Get a list of unvisited neighbors of the current cell
        int neighbors[4][2] = {
            {x - 1, y},
            {x + 1, y},
            {x, y - 1},
            {x, y + 1}
        };

        int numNeighbors = 4;

        // Remove any visited neighbors from the list
        for (int i = 0; i < numNeighbors; i++) {
            if (visited[neighbors[i][0]][neighbors[i][1]]) {
                neighbors[i][0] = -1;
                neighbors[i][1] = -1;
                numNeighbors--;
            }
        }

        // If there are no unvisited neighbors, backtrack
        if (numNeighbors == 0) {
            // Get the last visited cell
            int lastX = -1;
            int lastY = -1;
            for (int i = 0; i < MAZE_WIDTH; i++) {
                for (int j = 0; j < MAZE_HEIGHT; j++) {
                    if (visited[i][j]) {
                        lastX = i;
                        lastY = j;
                    }
                }
            }

            // Set the current cell as unvisited
            visited[x][y] = 0;

            // Move to the last visited cell
            x = lastX;
            y = lastY;
        } else {
            // Pick a random unvisited neighbor
            int i = rand() % numNeighbors;
            while (neighbors[i][0] == -1) {
                i = rand() % numNeighbors;
            }

            // Set the current cell as visited
            visited[x][y] = 1;

            // Move to the next cell
            x = neighbors[i][0];
            y = neighbors[i][1];
        }

        // If the current cell is the end of the maze, stop
        if (x == MAZE_WIDTH - 1 && y == MAZE_HEIGHT - 1) {
            break;
        }
    }
}

void printMaze() {
    for (int i = 0; i < MAZE_WIDTH; i++) {
        for (int j = 0; j < MAZE_HEIGHT; j++) {
            if (maze[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    generateMaze();
    printMaze();

    return 0;
}