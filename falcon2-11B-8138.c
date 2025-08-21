//Falcon2-11B DATASET v1.0 Category: Maze Route Finder ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_SIZE 100
#define MAX_COORD 20
#define ROW_SIZE 50
#define COL_SIZE 50

// Coordinate class to represent positions in the maze
struct Coordinate {
    int row;
    int col;
};

// Function to find a path in the maze
bool findMazePath(int startRow, int startCol, int goalRow, int goalCol) {
    int maze[MAX_SIZE][MAX_COORD];
    struct Coordinate start, goal;

    // Initialize the maze
    for (int i = 0; i < MAX_SIZE; i++) {
        for (int j = 0; j < MAX_COORD; j++) {
            maze[i][j] = 0;
        }
    }

    // Set the start and goal coordinates
    start.row = startRow;
    start.col = startCol;
    goal.row = goalRow;
    goal.col = goalCol;

    // Mark the start and goal coordinates as visited
    maze[start.row][start.col] = 1;
    maze[goal.row][goal.col] = 1;

    // Initialize a queue to store the coordinates to be visited
    struct Coordinate queue[MAX_SIZE];
    int queueSize = 0;

    // Enqueue the start coordinate
    queue[queueSize++] = start;

    // Loop until the queue is empty
    while (queueSize > 0) {
        // Dequeue the front coordinate from the queue
        struct Coordinate current = queue[0];
        queue[0] = queue[queueSize - 1];
        queueSize--;

        // If the current coordinate is the goal, return true
        if (current.row == goal.row && current.col == goal.col) {
            return true;
        }

        // Add the adjacent coordinates to the queue
        int numAdjacent = 0;
        if (current.row > 0 && maze[current.row - 1][current.col] == 0) {
            maze[current.row - 1][current.col] = 1;
            queue[queueSize++] = (struct Coordinate){.row = current.row - 1,.col = current.col};
            numAdjacent++;
        }
        if (current.row < ROW_SIZE - 1 && maze[current.row + 1][current.col] == 0) {
            maze[current.row + 1][current.col] = 1;
            queue[queueSize++] = (struct Coordinate){.row = current.row + 1,.col = current.col};
            numAdjacent++;
        }
        if (current.col > 0 && maze[current.row][current.col - 1] == 0) {
            maze[current.row][current.col - 1] = 1;
            queue[queueSize++] = (struct Coordinate){.row = current.row,.col = current.col - 1};
            numAdjacent++;
        }
        if (current.col < COL_SIZE - 1 && maze[current.row][current.col + 1] == 0) {
            maze[current.row][current.col + 1] = 1;
            queue[queueSize++] = (struct Coordinate){.row = current.row,.col = current.col + 1};
            numAdjacent++;
        }

        // If there are no adjacent unvisited coordinates, return false
        if (numAdjacent == 0) {
            return false;
        }
    }

    return false; // Never reached
}

int main() {
    int startRow = 0;
    int startCol = 0;
    int goalRow = 9;
    int goalCol = 9;

    bool success = findMazePath(startRow, startCol, goalRow, goalCol);

    if (success) {
        printf("Path found!\n");
    } else {
        printf("No path found.\n");
    }

    return 0;
}