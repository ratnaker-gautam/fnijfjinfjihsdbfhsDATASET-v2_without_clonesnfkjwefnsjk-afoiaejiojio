//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: energetic
#include <stdio.h>
#include <stdlib.h>

#define MAX 10 

// Define the maze and the dimensions
int maze[MAX][MAX] = {
    {0, 1, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 1, 0, 1, 1, 1, 1, 1, 0, 0},
    {0, 1, 0, 0, 0, 0, 0, 1, 0, 0},
    {0, 0, 0, 1, 1, 1, 0, 1, 0, 0},
    {1, 1, 0, 0, 0, 0, 0, 1, 0, 0},
    {0, 1, 1, 1, 1, 1, 0, 1, 1, 0},
    {0, 0, 0, 0, 0, 0, 0, 1, 0, 0},
    {0, 1, 1, 1, 0, 1, 1, 1, 0, 1},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 1, 1, 1, 1, 1, 1, 1, 1, 0}
};

int visited[MAX][MAX] = {0};
int path[MAX][MAX] = {0};

// Move directions: down, up, right, left
int dirX[] = {1, -1, 0, 0};
int dirY[] = {0, 0, 1, -1};

// Check if the position is valid and unvisited
int is_valid(int x, int y) {
    return (x >= 0 && y >= 0 && x < MAX && y < MAX && maze[x][y] == 0 && !visited[x][y]);
}

// DFS to find the path
int find_path(int x, int y, int exitX, int exitY) {
    // Mark the position as visited
    visited[x][y] = 1;
    path[x][y] = 1;

    // Check for exit
    if (x == exitX && y == exitY) {
        return 1;
    }

    // Explore neighbors
    for (int i = 0; i < 4; i++) {
        int newX = x + dirX[i];
        int newY = y + dirY[i];

        if (is_valid(newX, newY)) {
            if (find_path(newX, newY, exitX, exitY)) {
                return 1; // Found a path!
            }
        }
    }

    // Backtrack
    path[x][y] = 0;
    return 0;
}

// Display the path taken
void display_path() {
    printf("Path found:\n");
    for (int i = 0; i < MAX; i++) {
        for (int j = 0; j < MAX; j++) {
            if (path[i][j])
                printf(" * ");
            else
                printf(" - ");
        }
        printf("\n");
    }
}

int main() {
    printf("🎉 Welcome to the Maze Route Finder! 🎉\n");
    int startX = 0, startY = 0;
    int exitX = 9, exitY = 9;

    printf("Starting Point = (0,0) 🏁\n");
    printf("Exit Point = (9,9) 🏁\n");

    if (find_path(startX, startY, exitX, exitY)) {
        printf("🎊 Hooray! A path was found! 🎊\n");
        display_path();
    } else {
        printf("😔 No path exists to the exit! 😔\n");
    }

    return 0;
}