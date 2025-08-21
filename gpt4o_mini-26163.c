//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX 10

typedef struct {
    int x, y;
} Node;

typedef struct {
    Node* nodes;
    int size;
    int capacity;
} Path;

typedef struct {
    int grid[MAX][MAX];
    bool visited[MAX][MAX];
    int rows;
    int cols;
} Maze;

void initMaze(Maze* maze, int rows, int cols) {
    maze->rows = rows;
    maze->cols = cols;

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            maze->grid[i][j] = 1; // Fill with walls by default
            maze->visited[i][j] = false; // Not visited
        }
    }
}

void setAccessiblePath(Maze* maze, int x, int y) {
    if (x < 0 || x >= maze->rows || y < 0 || y >= maze->cols)
        return;
    maze->grid[x][y] = 0; // Set as accessible path
}

void displayMaze(Maze* maze) {
    for (int i = 0; i < maze->rows; i++) {
        for (int j = 0; j < maze->cols; j++) {
            printf("%d ", maze->grid[i][j]);
        }
        printf("\n");
    }
}

Path* createPath(int capacity) {
    Path* path = (Path*)malloc(sizeof(Path));
    path->size = 0;
    path->capacity = capacity;
    path->nodes = (Node*)malloc(capacity * sizeof(Node));
    return path;
}

void addNodeToPath(Path* path, int x, int y) {
    if (path->size < path->capacity) {
        path->nodes[path->size].x = x;
        path->nodes[path->size].y = y;
        path->size++;
    }
}

bool isValidMove(Maze* maze, int x, int y) {
    return (x >= 0 && x < maze->rows && y >= 0 && y < maze->cols && maze->grid[x][y] == 0 && !maze->visited[x][y]);
}

bool findPath(Maze* maze, int x, int y, Path* path) {
    if (x == maze->rows - 1 && y == maze->cols - 1) {
        addNodeToPath(path, x, y);
        return true; // Reached the target
    }

    if (!isValidMove(maze, x, y)) return false;

    maze->visited[x][y] = true; // Mark as visited
    addNodeToPath(path, x, y); // Add current node to the path

    // Move right
    if (findPath(maze, x, y + 1, path)) return true;
    // Move down
    if (findPath(maze, x + 1, y, path)) return true;
    // Move left
    if (findPath(maze, x, y - 1, path)) return true;
    // Move up
    if (findPath(maze, x - 1, y, path)) return true;

    maze->visited[x][y] = false; // Unmark visited
    path->size--; // Backtrack
    return false;
}

void printPath(Path* path) {
    printf("Path from (0,0) to (%d,%d):\n", MAX-1, MAX-1);
    for (int i = 0; i < path->size; i++) {
        printf("(%d, %d) ", path->nodes[i].x, path->nodes[i].y);
    }
    printf("\n");
}

int main() {
    Maze maze;
    initMaze(&maze, MAX, MAX);

    // Define a simple path
    setAccessiblePath(&maze, 0, 0);
    setAccessiblePath(&maze, 0, 1);
    setAccessiblePath(&maze, 0, 2);
    setAccessiblePath(&maze, 1, 2);
    setAccessiblePath(&maze, 2, 2);
    setAccessiblePath(&maze, 3, 2);
    setAccessiblePath(&maze, 3, 3);
    setAccessiblePath(&maze, 3, 4);
    setAccessiblePath(&maze, 4, 4);
    setAccessiblePath(&maze, 5, 4);
    setAccessiblePath(&maze, 6, 4);
    setAccessiblePath(&maze, 7, 4);
    setAccessiblePath(&maze, 7, 5);
    setAccessiblePath(&maze, 7, 6);
    setAccessiblePath(&maze, 8, 6);
    setAccessiblePath(&maze, 9, 6);
    setAccessiblePath(&maze, 9, 7);
    setAccessiblePath(&maze, 9, 8);
    setAccessiblePath(&maze, 9, 9);

    displayMaze(&maze);

    Path* path = createPath(100); // Create path with maximum 100 nodes
    if (findPath(&maze, 0, 0, path)) {
        printPath(path);
    } else {
        printf("No path found.\n");
    }

    free(path->nodes);
    free(path);
    return 0;
}