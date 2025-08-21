//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>

#define N 10 // Size of the maze
#define PATH ' ' // Empty path
#define WALL '*' // Wall

// Directions
int rowDir[] = {0, 1, 0, -1}; // Right, Down, Left, Up
int colDir[] = {1, 0, -1, 0};

// Maze structure
typedef struct {
    char layout[N][N];
    int startX;
    int startY;
    int endX;
    int endY;
} Maze;

// Function to initialize the maze
void initializeMaze(Maze* maze) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            maze->layout[i][j] = PATH;
        }
    }

    // Create walls
    for (int i = 0; i < N; i++) {
        maze->layout[i][0] = WALL; // Left wall
        maze->layout[i][N - 1] = WALL; // Right wall
        maze->layout[0][i] = WALL; // Top wall
        maze->layout[N - 1][i] = WALL; // Bottom wall
    }

    // Add random walls
    for (int i = 1; i < N - 1; i++) {
        for (int j = 1; j < N - 1; j++) {
            if (rand() % 5 == 0) {
                maze->layout[i][j] = WALL;
            }
        }
    }

    // Define start and end points
    maze->startX = 1;
    maze->startY = 1;
    maze->endX = N - 2;
    maze->endY = N - 2;
    maze->layout[maze->startX][maze->startY] = 'S'; // Start
    maze->layout[maze->endX][maze->endY] = 'E'; // End
}

// Function to print the maze
void printMaze(const Maze* maze) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%c ", maze->layout[i][j]);
        }
        printf("\n");
    }
}

// Recursive function to find the path using backtracking
int findPath(Maze* maze, int x, int y) {
    // Check if the current position is the end
    if (x == maze->endX && y == maze->endY) {
        return 1; // Path found
    }

    // Mark the position as visited
    maze->layout[x][y] = '.'; // Mark visited with a dot

    // Explore all directions
    for (int direction = 0; direction < 4; direction++) {
        int newX = x + rowDir[direction];
        int newY = y + colDir[direction];

        // Check boundaries and if the next position is valid
        if (newX >= 0 && newX < N && newY >= 0 && newY < N) {
            if (maze->layout[newX][newY] == PATH || maze->layout[newX][newY] == 'E') {
                if (findPath(maze, newX, newY)) {
                    return 1; // Path found
                }
            }
        }
    }

    // Backtrack: unmark the position
    maze->layout[x][y] = PATH; 
    return 0; // No path found
}

int main() {
    Maze maze;
    initializeMaze(&maze);
    printf("Generated Maze:\n");
    printMaze(&maze);

    if (findPath(&maze, maze.startX, maze.startY)) {
        printf("\nPath Found!\n");
    } else {
        printf("\nNo Path Found!\n");
    }

    printf("Maze Solution:\n");
    printMaze(&maze); // Print the solution showing visited nodes

    return 0;
}