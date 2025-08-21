//Falcon2-11B DATASET v1.0 Category: Maze Route Finder ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Define the maze as an array of booleans
bool maze[20][20];

// Initialize the maze with walls
void initMaze() {
    for (int i = 0; i < 20; i++) {
        for (int j = 0; j < 20; j++) {
            maze[i][j] = true;
        }
    }
}

// Check if a cell is a wall
bool isWall(int x, int y) {
    return maze[x][y];
}

// Check if a cell is empty
bool isEmpty(int x, int y) {
    return!maze[x][y];
}

// Check if a cell is reachable from (x0, y0)
bool isReachable(int x0, int y0, int x1, int y1) {
    if (x0 == x1 && y0 == y1) {
        return true;
    }
    if (x0 < 0 || x0 >= 20 || y0 < 0 || y0 >= 20 || isWall(x0, y0)) {
        return false;
    }
    if (x1 < 0 || x1 >= 20 || y1 < 0 || y1 >= 20 || isWall(x1, y1)) {
        return false;
    }
    return isReachable(x0, y0 + 1, x1, y1) || isReachable(x0, y0 - 1, x1, y1) || isReachable(x0, y0, x1, y1 + 1) || isReachable(x0, y0, x1, y1 - 1);
}

// Find the route through the maze
void findRoute() {
    int x0 = 9;
    int y0 = 9;
    int x1 = 14;
    int y1 = 14;

    while (!isReachable(x0, y0, x1, y1)) {
        if (x0 == 0 || x0 == 19 || y0 == 0 || y0 == 19) {
            printf("No route found.\n");
            return;
        }
        x0--;
        y0--;
    }

    printf("Route found:\n");
    while (x0!= x1 || y0!= y1) {
        if (x0 == x1 && y0 == y1) {
            printf("%d %d\n", x0, y0);
        } else if (x0 < x1) {
            printf("%d %d\n", x0, y0);
            x0++;
        } else {
            printf("%d %d\n", x0, y0);
            y0--;
        }
    }
}

int main() {
    initMaze();

    findRoute();

    return 0;
}