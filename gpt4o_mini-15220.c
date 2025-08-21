//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAZE_SIZE 10

int maze[MAZE_SIZE][MAZE_SIZE] = {
    {1, 0, 1, 1, 1, 0, 1, 0, 0, 1},
    {1, 0, 1, 0, 1, 1, 1, 0, 1, 1},
    {1, 0, 0, 0, 0, 1, 0, 0, 1, 1},
    {1, 1, 1, 1, 0, 1, 1, 1, 0, 1},
    {0, 0, 0, 1, 0, 0, 0, 1, 0, 1},
    {1, 1, 0, 1, 1, 1, 0, 1, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 1, 0, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1}
};

bool visited[MAZE_SIZE][MAZE_SIZE] = {false};

void printMaze() {
    for (int i = 0; i < MAZE_SIZE; i++) {
        for (int j = 0; j < MAZE_SIZE; j++) {
            if (maze[i][j] == 1) printf(" • ");
            else printf("   ");
        }
        printf("\n");
    }
    printf("\n");
}

bool findRoute(int x, int y) {
    if (x < 0 || y < 0 || x >= MAZE_SIZE || y >= MAZE_SIZE) return false;
    if (maze[x][y] == 0 || visited[x][y]) return false;

    visited[x][y] = true; // Mark the cell as visited

    // Check if we reached the exit (bottom-right corner)
    if (x == MAZE_SIZE-1 && y == MAZE_SIZE-1) {
        printf("Found exit at (%d, %d)!\n", x, y);
        return true;
    }

    // Explore neighbors: down, up, right, left
    if (findRoute(x + 1, y) || findRoute(x - 1, y) || 
        findRoute(x, y + 1) || findRoute(x, y - 1)) {
        return true; // Route found
    }

    // Backtrack
    visited[x][y] = false; 
    return false;
}

int main() {
    printf("Maze Structure:\n");
    printMaze();

    // Automated comment on exploration
    printf("Embarking on an epic quest through the maze...\n");
    if (findRoute(0, 0)) {
        printf("The adventurer has successfully navigated the maze!\n");
    } else {
        printf("Alas, the maze remains unsolved!\n");
    }

    return 0;
}