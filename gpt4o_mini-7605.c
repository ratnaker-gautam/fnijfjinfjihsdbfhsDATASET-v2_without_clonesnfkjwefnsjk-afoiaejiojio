//GPT-4o-mini DATASET v1.0 Category: Recursive ; Style: intelligent
#include <stdio.h>
#include <stdbool.h>

#define N 5 // Size of the maze

// Function prototypes
void printMaze(int maze[N][N]);
bool solveMaze(int maze[N][N], int x, int y, int solution[N][N]);
bool isSafe(int maze[N][N], int x, int y);

// Directions for movement in the maze (down, up, right, left)
int moveX[] = {1, -1, 0, 0};
int moveY[] = {0, 0, 1, -1};

int main() {
    int maze[N][N] = {
        {1, 0, 0, 0, 0},
        {1, 1, 0, 1, 0},
        {0, 1, 0, 1, 0},
        {0, 1, 1, 1, 0},
        {0, 0, 0, 0, 1}
    };

    int solution[N][N] = {0};

    if (solveMaze(maze, 0, 0, solution)) {
        printf("Solution Path:\n");
        printMaze(solution);
    } else {
        printf("No solution found!\n");
    }

    return 0;
}

void printMaze(int maze[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (maze[i][j] == 1) {
                printf(" * ");
            } else {
                printf(" . ");
            }
        }
        printf("\n");
    }
    printf("\n");
}

bool solveMaze(int maze[N][N], int x, int y, int solution[N][N]) {
    // If (x, y) is the destination, return true
    if (x == N-1 && y == N-1) {
        solution[x][y] = 1;
        return true;
    }

    // Check if maze[x][y] is valid
    if (isSafe(maze, x, y)) {
        // Mark x, y as part of solution path
        solution[x][y] = 1;

        // Move in the x direction
        for (int i = 0; i < 4; i++) {
            // Move to next cell in the direction
            if (solveMaze(maze, x + moveX[i], y + moveY[i], solution)) {
                return true;
            }
        }

        // If none of the moves work out, unmark x, y (backtrack)
        solution[x][y] = 0;
        return false;
    }

    return false;
}

bool isSafe(int maze[N][N], int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == 1);
}