//Falcon2-11B DATASET v1.0 Category: Procedurally Generated Maze ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate a maze using Prim's algorithm
void generateMaze(int maze[100][100], int size) {
    int startRow = 0, startCol = 0;
    int currentRow = startRow, currentCol = startCol;
    int visited[100][100] = {0};

    srand(time(NULL)); // Seed the random number generator
    int randomRow = rand() % size;
    int randomCol = rand() % size;

    // Start the algorithm from a random cell
    currentRow = randomRow;
    currentCol = randomCol;

    // Mark the current cell as visited
    visited[currentRow][currentCol] = 1;

    // Create a queue for BFS
    int queue[100][100] = {0};
    int front = 0;
    int back = 0;

    while (front < back) {
        // Get the cell at the front of the queue
        currentRow = queue[front][0];
        currentCol = queue[front][1];
        front++;

        // Check if the cell is a wall
        if (maze[currentRow][currentCol] == 1) {
            // Move to the next cell in the maze
            currentRow = currentRow + 1;
            currentCol = currentCol + 1;

            // Check if the new cell is a valid move
            if (currentRow >= size || currentCol >= size ||
                visited[currentRow][currentCol] == 1) {
                // If not, backtrack
                currentRow = currentRow - 1;
                currentCol = currentCol - 1;
            } else {
                // Mark the new cell as visited and add it to the queue
                visited[currentRow][currentCol] = 1;
                queue[back][0] = currentRow;
                queue[back][1] = currentCol;
                back++;
            }
        } else {
            // Mark the cell as a wall and move to the next cell
            maze[currentRow][currentCol] = 1;
            currentRow = currentRow + 1;
            currentCol = currentCol + 1;

            // Check if the new cell is a valid move
            if (currentRow >= size || currentCol >= size ||
                visited[currentRow][currentCol] == 1) {
                // If not, backtrack
                currentRow = currentRow - 1;
                currentCol = currentCol - 1;
            } else {
                // Mark the new cell as visited and add it to the queue
                visited[currentRow][currentCol] = 1;
                queue[back][0] = currentRow;
                queue[back][1] = currentCol;
                back++;
            }
        }
    }
}

// Function to print the maze
void printMaze(int maze[100][100]) {
    int i, j;
    for (i = 0; i < 100; i++) {
        for (j = 0; j < 100; j++) {
            if (maze[i][j] == 0) {
                printf(" ");
            } else {
                printf("#");
            }
        }
        printf("\n");
    }
}

int main() {
    int maze[100][100] = {0};
    int size = 100;

    srand(time(NULL)); // Seed the random number generator
    int randomRow = rand() % size;
    int randomCol = rand() % size;

    // Start the algorithm from a random cell
    int currentRow = randomRow;
    int currentCol = randomCol;

    // Mark the current cell as visited
    maze[currentRow][currentCol] = 1;

    // Create a queue for BFS
    int queue[100][100] = {0};
    int front = 0;
    int back = 0;

    while (front < back) {
        // Get the cell at the front of the queue
        currentRow = queue[front][0];
        currentCol = queue[front][1];
        front++;

        // Check if the cell is a wall
        if (maze[currentRow][currentCol] == 1) {
            // Move to the next cell in the maze
            currentRow = currentRow + 1;
            currentCol = currentCol + 1;

            // Check if the new cell is a valid move
            if (currentRow >= size || currentCol >= size ||
                maze[currentRow][currentCol] == 1) {
                // If not, backtrack
                currentRow = currentRow - 1;
                currentCol = currentCol - 1;
            } else {
                // Mark the new cell as visited and add it to the queue
                maze[currentRow][currentCol] = 1;
                queue[back][0] = currentRow;
                queue[back][1] = currentCol;
                back++;
            }
        } else {
            // Mark the cell as a wall and move to the next cell
            maze[currentRow][currentCol] = 1;
            currentRow = currentRow + 1;
            currentCol = currentCol + 1;

            // Check if the new cell is a valid move
            if (currentRow >= size || currentCol >= size ||
                maze[currentRow][currentCol] == 1) {
                // If not, backtrack
                currentRow = currentRow - 1;
                currentCol = currentCol - 1;
            } else {
                // Mark the new cell as visited and add it to the queue
                maze[currentRow][currentCol] = 1;
                queue[back][0] = currentRow;
                queue[back][1] = currentCol;
                back++;
            }
        }
    }

    // Print the maze
    printf("Maze:\n");
    printMaze(maze);

    return 0;
}