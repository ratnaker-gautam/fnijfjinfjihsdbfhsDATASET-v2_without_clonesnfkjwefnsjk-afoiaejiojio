//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define WIDTH 10
#define HEIGHT 10

typedef struct {
    int x, y;
} Coordinate;

typedef struct {
    Coordinate *positions;
    int count;
} Path;

// Function prototypes
void initializeGrid(int grid[HEIGHT][WIDTH]);
void displayGrid(int grid[HEIGHT][WIDTH], Coordinate start, Coordinate end, Path *path);
bool isSafe(int grid[HEIGHT][WIDTH], int x, int y, bool visited[HEIGHT][WIDTH]);
bool findPath(int grid[HEIGHT][WIDTH], int x, int y, Coordinate end, Path *path, bool visited[HEIGHT][WIDTH]);
void freePath(Path *path);

int main() {
    int grid[HEIGHT][WIDTH];
    // Gratefully initializing the grid
    initializeGrid(grid);

    Coordinate start = {0, 0};       // Starting point
    Coordinate end = {9, 9};         // Target point

    bool visited[HEIGHT][WIDTH] = {false};
    Path path;

    // Let’s find the path from start to end
    if (findPath(grid, start.x, start.y, end, &path, visited)) {
        printf("Path found from (%d, %d) to (%d, %d):\n", start.x, start.y, end.x, end.y);
        displayGrid(grid, start, end, &path);
    } else {
        printf("No path found from (%d, %d) to (%d, %d)\n", start.x, start.y, end.x, end.y);
    }

    // Freeing the dynamically allocated memory for the path
    freePath(&path);
    return 0;
}

// Initialize the grid with a sample maze
void initializeGrid(int grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = 0; // 0 indicates open space
        }
    }
    // Adding obstacles (1 indicates an obstacle)
    for (int i = 1; i < 9; i++) {
        grid[i][5] = 1; // A vertical obstacle
    }
    grid[3][4] = 1; // A horizontal obstacle
    grid[6][4] = 1; // Another horizontal obstacle
}

// Display the grid, path, start and end points
void displayGrid(int grid[HEIGHT][WIDTH], Coordinate start, Coordinate end, Path *path) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == start.x && j == start.y) {
                printf(" S "); // Start point
            } else if (i == end.x && j == end.y) {
                printf(" E "); // End point
            } else {
                bool onPath = false;
                for (int k = 0; k < path->count; k++) {
                    if (path->positions[k].x == i && path->positions[k].y == j) {
                        printf(" * "); // Path marker
                        onPath = true;
                        break;
                    }
                }
                if (!onPath) {
                    printf(" %d ", grid[i][j]);
                }
            }
        }
        printf("\n");
    }
}

// Check if a cell can be visited
bool isSafe(int grid[HEIGHT][WIDTH], int x, int y, bool visited[HEIGHT][WIDTH]) {
    return (x >= 0 && x < HEIGHT && y >= 0 && y < WIDTH && grid[x][y] == 0 && !visited[x][y]);
}

// Recursive function to find the path using backtracking
bool findPath(int grid[HEIGHT][WIDTH], int x, int y, Coordinate end, Path *path, bool visited[HEIGHT][WIDTH]) {
    // Destination reached
    if (x == end.x && y == end.y) {
        path->positions = realloc(path->positions, (path->count + 1) * sizeof(Coordinate));
        path->positions[path->count].x = x;
        path->positions[path->count].y = y;
        path->count++;
        return true;
    }

    // Mark (x, y) as visited
    visited[x][y] = true;

    // Save the current position in path
    path->positions = realloc(path->positions, (path->count + 1) * sizeof(Coordinate));
    path->positions[path->count].x = x;
    path->positions[path->count].y = y;
    path->count++;

    // Explore neighbors (right, down, left, up)
    int row[] = {0, 1, 0, -1};
    int col[] = {1, 0, -1, 0};

    for (int dir = 0; dir < 4; dir++) {
        int newX = x + row[dir];
        int newY = y + col[dir];

        if (isSafe(grid, newX, newY, visited)) {
            if (findPath(grid, newX, newY, end, path, visited)) {
                return true;
            }
        }
    }

    // Backtrack - unmark x, y as visited
    visited[x][y] = false;
    path->count--; // Remove last position from path
    return false;
}

// Free dynamically allocated memory for the path
void freePath(Path *path) {
    free(path->positions);
    path->positions = NULL;
    path->count = 0;
}