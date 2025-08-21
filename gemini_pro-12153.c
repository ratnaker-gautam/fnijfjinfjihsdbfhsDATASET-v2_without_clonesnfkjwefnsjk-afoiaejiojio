//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAZE_WIDTH 20
#define MAZE_HEIGHT 20

int maze[MAZE_WIDTH][MAZE_HEIGHT];

// Procedurally generate a maze using a recursive backtracker algorithm
void generateMaze() {
    // Initialize the maze with walls
    for (int i = 0; i < MAZE_WIDTH; i++) {
        for (int j = 0; j < MAZE_HEIGHT; j++) {
            maze[i][j] = 1;
        }
    }

    // Set the starting position
    int currentX = 0;
    int currentY = 0;

    // Create a stack to keep track of our path
    int stack[MAZE_WIDTH * MAZE_HEIGHT][2];
    int stackSize = 0;

    // While we haven't reached the end of the maze
    while (currentX != MAZE_WIDTH - 1 || currentY != MAZE_HEIGHT - 1) {
        // Get a list of all possible moves
        int moves[4][2] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};
        int numMoves = 0;
        for (int i = 0; i < 4; i++) {
            int nextX = currentX + moves[i][0];
            int nextY = currentY + moves[i][1];
            if (nextX >= 0 && nextX < MAZE_WIDTH && nextY >= 0 && nextY < MAZE_HEIGHT && maze[nextX][nextY] == 1) {
                moves[numMoves][0] = nextX;
                moves[numMoves][1] = nextY;
                numMoves++;
            }
        }

        // If there are no possible moves, backtrack
        if (numMoves == 0) {
            if (stackSize == 0) {
                // We're stuck!
                printf("We're stuck! Oh no!\n");
                return;
            }
            currentX = stack[stackSize - 1][0];
            currentY = stack[stackSize - 1][1];
            stackSize--;
            continue;
        }

        // Choose a random move
        int randomMove = rand() % numMoves;
        int nextX = moves[randomMove][0];
        int nextY = moves[randomMove][1];

        // Push our current position onto the stack
        stack[stackSize][0] = currentX;
        stack[stackSize][1] = currentY;
        stackSize++;

        // Move to the next position
        currentX = nextX;
        currentY = nextY;

        // Set the current position to an open space
        maze[currentX][currentY] = 0;
    }
}

// Print the maze to the console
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
    srand(time(NULL));

    generateMaze();
    printMaze();

    return 0;
}