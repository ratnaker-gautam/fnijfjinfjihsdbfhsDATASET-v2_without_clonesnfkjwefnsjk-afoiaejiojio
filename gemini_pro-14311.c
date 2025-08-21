//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: standalone
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

typedef struct {
    int x;
    int y;
} Point;

typedef enum {
    EMPTY,
    WALL,
    START,
    END
} CellType;

typedef struct {
    CellType cells[MAX_SIZE][MAX_SIZE];
    int width;
    int height;
} Maze;

Maze maze;

void initMaze(int width, int height) {
    maze.width = width;
    maze.height = height;

    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height; j++) {
            maze.cells[i][j] = EMPTY;
        }
    }

    // Set the starting and ending points
    maze.cells[0][0] = START;
    maze.cells[width - 1][height - 1] = END;
}

void printMaze() {
    for (int i = 0; i < maze.width; i++) {
        for (int j = 0; j < maze.height; j++) {
            switch (maze.cells[i][j]) {
                case EMPTY:
                    printf(" ");
                    break;
                case WALL:
                    printf("#");
                    break;
                case START:
                    printf("S");
                    break;
                case END:
                    printf("E");
                    break;
            }
        }
        printf("\n");
    }
}

int findPath(Point current, Point destination) {
    // Check if we have reached the destination
    if (current.x == destination.x && current.y == destination.y) {
        return 1;
    }

    // Mark the current cell as visited
    maze.cells[current.x][current.y] = WALL;

    // Try to move in all four directions
    int found = 0;
    if (current.x > 0 && maze.cells[current.x - 1][current.y] != WALL) {
        found = findPath((Point) {current.x - 1, current.y}, destination);
    }
    if (!found && current.y > 0 && maze.cells[current.x][current.y - 1] != WALL) {
        found = findPath((Point) {current.x, current.y - 1}, destination);
    }
    if (!found && current.x < maze.width - 1 && maze.cells[current.x + 1][current.y] != WALL) {
        found = findPath((Point) {current.x + 1, current.y}, destination);
    }
    if (!found && current.y < maze.height - 1 && maze.cells[current.x][current.y + 1] != WALL) {
        found = findPath((Point) {current.x, current.y + 1}, destination);
    }

    // If we found a path, return true
    return found;
}

int main() {
    // Initialize the maze
    initMaze(10, 10);

    // Print the maze
    printMaze();

    // Find the path from the starting point to the ending point
    Point start = {0, 0};
    Point end = {9, 9};
    int found = findPath(start, end);

    // Print the result
    if (found) {
        printf("Path found!\n");
    } else {
        printf("No path found.\n");
    }

    return 0;
}