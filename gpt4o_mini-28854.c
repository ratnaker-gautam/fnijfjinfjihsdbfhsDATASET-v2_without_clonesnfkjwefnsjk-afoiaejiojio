//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define N 10

// Maze structure
char maze[N][N] = {
    {'S', '1', '1', '0', '0', '1', '1', '1', '1', '1'},
    {'0', '1', '0', '0', '1', '0', '0', '0', '0', '1'},
    {'0', '1', '1', '0', '1', '1', '1', '1', '0', '1'},
    {'0', '0', '0', '0', '0', '1', '0', '0', '0', 'G'},
    {'1', '1', '1', '1', '0', '1', '1', '1', '1', '1'},
    {'1', '1', '0', '0', '0', '0', '0', '1', '1', '1'},
    {'1', '0', '1', '1', '1', '1', '0', '0', '0', '1'},
    {'0', '0', '0', '0', '0', '0', '1', '1', '1', '1'},
    {'0', '1', '1', '1', '1', '0', '0', '0', '0', '1'},
    {'1', '1', '1', '1', '1', '1', '1', 'G', '1', '1'}
};

typedef struct {
    int x, y;
} Position;

// Directions: right, down, left, up
int directionX[4] = {0, 1, 0, -1};
int directionY[4] = {1, 0, -1, 0};

// Function prototypes
void printMaze();
bool isSafe(int x, int y);
bool solveMaze(Position current);

int main() {
    printf("Welcome to the Mind-Bending Maze Route Finder!\n");
    printMaze();

    Position start = {0, 0}; // Start position (0, 0)
    printf("\nFinding route...\n");
    
    if (solveMaze(start)) {
        printf("A way out has been found!\n");
    } else {
        printf("No way out exists...\n");
    }
    
    return 0;
}

void printMaze() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
}

bool isSafe(int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && (maze[x][y] == '0' || maze[x][y] == 'G'));
}

bool solveMaze(Position current) {
    // Check if current position is the goal
    if (maze[current.x][current.y] == 'G') {
        return true;
    }

    // Mark the current cell as visited
    maze[current.x][current.y] = 'V';

    // Explore the four possible directions
    for (int i = 0; i < 4; i++) {
        int nextX = current.x + directionX[i];
        int nextY = current.y + directionY[i];

        if (isSafe(nextX, nextY)) {
            // Recursively call solveMaze for the next position
            if (solveMaze((Position){nextX, nextY})) {
                return true;
            }
        }
    }

    // Unmark this cell as part of the path to allow alternative routes
    maze[current.x][current.y] = '0';
    return false;
}