//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: innovative
#include <stdio.h>
#include <stdlib.h>

#define N 10
#define M 10

// Directions for movement: down, up, right, left
int row[] = { 1, -1, 0, 0 };
int col[] = { 0, 0, 1, -1 };

// Structure to hold coordinates
typedef struct {
    int x, y;
} Point;

void printMaze(int maze[N][M]);
int isValid(int maze[N][M], int visited[N][M], int x, int y);
int findPath(int maze[N][M], int visited[N][M], int x, int y, Point path[], int *pathIndex);
void printSolution(Point path[], int pathIndex);

int main() {
    int maze[N][M] = {
        { 0, 0, 1, 0, 0, 0, 0, 1, 0, 0 },
        { 0, 0, 1, 0, 1, 1, 0, 1, 0, 0 },
        { 0, 0, 1, 0, 0, 1, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 1, 1, 1, 1, 1, 0 },
        { 0, 1, 1, 0, 0, 0, 0, 0, 1, 0 },
        { 0, 0, 0, 1, 1, 1, 0, 1, 1, 0 },
        { 0, 1, 0, 0, 0, 0, 0, 0, 1, 0 },
        { 0, 1, 1, 1, 1, 1, 1, 1, 1, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 1, 1, 1, 1, 1, 1, 1, 1, 0 }
    };

    int visited[N][M] = { 0 };
    Point path[N * M];
    int pathIndex = 0;

    printf("Maze:\n");
    printMaze(maze);

    if (findPath(maze, visited, 0, 0, path, &pathIndex)) {
        printf("Path found:\n");
        printSolution(path, pathIndex);
    } else {
        printf("No path found.\n");
    }

    return 0;
}

// Function to print the maze
void printMaze(int maze[N][M]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            printf("%d ", maze[i][j]);
        }
        printf("\n");
    }
}

// Function to check if the next move is valid
int isValid(int maze[N][M], int visited[N][M], int x, int y) {
    if (x >= 0 && y >= 0 && x < N && y < M && 
        maze[x][y] == 0 && !visited[x][y]) {
        return 1;
    }
    return 0;
}

// Function to perform the recursive backtracking
int findPath(int maze[N][M], int visited[N][M], int x, int y, Point path[], int *pathIndex) {
    if (x == N - 1 && y == M - 1) {
        path[(*pathIndex)++] = (Point) { x, y }; // Add to path
        return 1;
    }

    if (isValid(maze, visited, x, y)) {
        visited[x][y] = 1; // Mark as visited
        path[(*pathIndex)++] = (Point) { x, y }; // Add to path

        // Recursively explore each direction
        for (int dir = 0; dir < 4; dir++) {
            int newX = x + row[dir];
            int newY = y + col[dir];
            if (findPath(maze, visited, newX, newY, path, pathIndex)) {
                return 1;
            }
        }

        // Backtrack if no path is found
        (*pathIndex)--; // Remove last point added
        visited[x][y] = 0; // Unmark
    }

    return 0;
}

// Function to print the solution path
void printSolution(Point path[], int pathIndex) {
    for (int i = 0; i < pathIndex; i++) {
        printf("(%d, %d) ", path[i].x, path[i].y);
    }
    printf("\n");
}