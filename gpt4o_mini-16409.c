//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: brave
#include <stdio.h>
#include <stdlib.h>

#define MAX 10
#define WALL '1'
#define PATH '0'
#define VISITED '2'

typedef struct {
    int x;
    int y;
} Point;

char maze[MAX][MAX] = {
    {'0', '1', '0', '0', '0', '0', '1', '1', '1', '0'},
    {'0', '1', '0', '1', '1', '0', '0', '0', '0', '0'},
    {'0', '1', '0', '0', '1', '1', '1', '0', '1', '1'},
    {'0', '0', '0', '1', '0', '0', '0', '1', '0', '0'},
    {'1', '1', '0', '1', '1', '1', '0', '1', '1', '0'},
    {'0', '0', '0', '0', '0', '0', '0', '0', '0', '0'},
    {'0', '1', '1', '1', '1', '1', '1', '1', '0', '1'},
    {'0', '0', '0', '0', '0', '0', '0', '1', '0', '1'},
    {'1', '1', '1', '0', '1', '1', '1', '1', '0', '1'},
    {'0', '0', '0', '0', '0', '0', '0', '0', '0', 'E'}
};

void printMaze() {
    for (int i = 0; i < MAX; i++) {
        for (int j = 0; j < MAX; j++) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
}

int isSafe(int x, int y) {
    return (x >= 0 && x < MAX && y >= 0 && y < MAX && (maze[x][y] == PATH || maze[x][y] == 'E'));
}

void markVisited(int x, int y) {
    if (maze[x][y] == PATH) {
        maze[x][y] = VISITED;
    }
}

void unmarkVisited(int x, int y) {
    if (maze[x][y] == VISITED) {
        maze[x][y] = PATH;
    }
}

int dfs(Point start, Point end) {
    if (start.x == end.x && start.y == end.y) {
        return 1; // Path found
    }

    if (isSafe(start.x, start.y)) {
        markVisited(start.x, start.y); // Mark the cell as visited
        // Exploring the neighbors: down, up, right, left
        Point moves[] = {
            {start.x + 1, start.y},
            {start.x - 1, start.y},
            {start.x, start.y + 1},
            {start.x, start.y - 1}
        };

        for (int i = 0; i < 4; i++) {
            if (dfs(moves[i], end)) {
                return 1; // Path found in the recursive call
            }
        }

        unmarkVisited(start.x, start.y); // Unmark the cell if no path found
    }
    return 0; // No path found from this position
}

int main() {
    printf("Maze:\n");
    printMaze();

    Point start = {0, 0}; // Start position (0, 0)
    Point end = {9, 9};   // End position (9, 9)

    if (dfs(start, end)) {
        printf("A path has been found from the start to the end!\n");
    } else {
        printf("No path exists from the start to the end.\n");
    }

    return 0;
}