//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define N 5
#define PATH 'P'
#define WALL '#'
#define SPACE ' '

typedef struct {
    int x, y;
} Point;

char grid[N][N] = {
    {SPACE, WALL, SPACE, SPACE, SPACE},
    {SPACE, WALL, SPACE, WALL, SPACE},
    {SPACE, SPACE, SPACE, WALL, SPACE},
    {WALL, WALL, SPACE, SPACE, SPACE},
    {SPACE, SPACE, WALL, WALL, SPACE}
};

void printGrid(char grid[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
}

bool isSafe(int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && grid[x][y] != WALL);
}

bool pathfinder(Point start, Point end) {
    if (start.x == end.x && start.y == end.y) {
        return true;
    }

    if (isSafe(start.x, start.y)) {
        grid[start.x][start.y] = PATH;

        Point moves[4] = {
            {start.x + 1, start.y}, // Down
            {start.x - 1, start.y}, // Up
            {start.x, start.y + 1}, // Right
            {start.x, start.y - 1}  // Left
        };

        for (int i = 0; i < 4; i++) {
            if (pathfinder(moves[i], end)) {
                return true;
            }
        }

        grid[start.x][start.y] = SPACE; // Backtrack
    }
    return false;
}

int main() {
    printf("Initial Grid:\n");
    printGrid(grid);

    Point start = {0, 0}; // Starting at top-left corner
    Point end = {4, 4};   // Target is bottom-right corner

    if (pathfinder(start, end)) {
        printf("Path found:\n");
        printGrid(grid);
    } else {
        printf("No path exists.\n");
    }

    return 0;
}