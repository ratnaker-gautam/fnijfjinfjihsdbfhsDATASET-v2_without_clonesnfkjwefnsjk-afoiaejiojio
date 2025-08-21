//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

#define SIZE 10
#define EMPTY 0
#define WALL 1
#define PATH 2

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point points[SIZE * SIZE];
    int count;
} Path;

int maze[SIZE][SIZE] = {
    {EMPTY, EMPTY, WALL, EMPTY, EMPTY, EMPTY, WALL, EMPTY, WALL, EMPTY},
    {WALL, EMPTY, WALL, EMPTY, WALL, EMPTY, WALL, EMPTY, WALL, EMPTY},
    {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
    {WALL, WALL, WALL, WALL, WALL, WALL, WALL, WALL, WALL, WALL},
    {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, WALL, EMPTY, EMPTY, EMPTY, EMPTY},
    {WALL, WALL, WALL, WALL, EMPTY, WALL, EMPTY, WALL, WALL, WALL},
    {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
    {WALL, EMPTY, WALL, WALL, WALL, WALL, WALL, WALL, WALL, WALL},
    {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
    {WALL, EMPTY, WALL, EMPTY, WALL, WALL, WALL, EMPTY, EMPTY, EMPTY}
};

Point start = {0, 0};
Point end = {SIZE - 1, SIZE - 1};

void printMaze() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (maze[i][j] == WALL) printf("█ ");
            else if (maze[i][j] == PATH) printf("• ");
            else printf("  ");
        }
        printf("\n");
    }
    printf("\n");
}

bool isSafe(int x, int y) {
    return (x >= 0 && x < SIZE && y >= 0 && y < SIZE && maze[x][y] == EMPTY);
}

void surrealJourney(Path *foundPath, int x, int y) {
    if (x == end.x && y == end.y) {
        foundPath->points[foundPath->count++] = (Point){x, y};
        maze[x][y] = PATH; // Mark as part of path
        return;
    }

    if (!isSafe(x, y)) return;

    maze[x][y] = PATH; // Mark as part of path
    foundPath->points[foundPath->count++] = (Point){x, y};

    // Explore the surreal world in four directions
    surrealJourney(foundPath, x + 1, y); // Down
    surrealJourney(foundPath, x, y + 1); // Right
    surrealJourney(foundPath, x - 1, y); // Up
    surrealJourney(foundPath, x, y - 1); // Left

    // Unmark the point for other paths
    maze[x][y] = EMPTY;
    foundPath->count--; // Backtrack
}

void findPath() {
    Path foundPath = {.count = 0};
    surrealJourney(&foundPath, start.x, start.y);
    
    if (foundPath.count > 0) {
        printf("Path found:\n");
        for (int i = 0; i < foundPath.count; i++) {
            Point p = foundPath.points[i];
            maze[p.x][p.y] = PATH; // Mark the final path
        }
    } else {
        printf("No path found.\n");
    }
    
    printMaze();
}

int main() {
    printf("A surreal maze awaits:\n\n");
    printMaze();
    findPath();
    
    printf("The maze after the surreal escapade:\n");
    printMaze();
    
    return 0;
}