//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAZE_SIZE 10
#define START_X 0
#define START_Y 0
#define END_X 9
#define END_Y 9

char maze[MAZE_SIZE][MAZE_SIZE] = {
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
    {'#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#'},
    {'#', ' ', '#', '#', '#', '#', '#', '#', ' ', '#'},
    {'#', ' ', '#', ' ', ' ', ' ', ' ', ' ', ' ', '#'},
    {'#', ' ', '#', '#', ' ', '#', '#', '#', ' ', '#'},
    {'#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#'},
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'}
};

int visited[MAZE_SIZE][MAZE_SIZE];

int main() {
    int x, y;
    int steps = 0;

    // Initialize the visited array
    for (x = 0; x < MAZE_SIZE; x++) {
        for (y = 0; y < MAZE_SIZE; y++) {
            visited[x][y] = 0;
        }
    }

    // Start at the start position
    x = START_X;
    y = START_Y;

    // While we haven't reached the end position
    while (x != END_X || y != END_Y) {
        // Mark the current position as visited
        visited[x][y] = 1;

        // Check if we can move up
        if (x > 0 && maze[x - 1][y] != '#' && !visited[x - 1][y]) {
            x--;
            steps++;
        }
        // Check if we can move right
        else if (y < MAZE_SIZE - 1 && maze[x][y + 1] != '#' && !visited[x][y + 1]) {
            y++;
            steps++;
        }
        // Check if we can move down
        else if (x < MAZE_SIZE - 1 && maze[x + 1][y] != '#' && !visited[x + 1][y]) {
            x++;
            steps++;
        }
        // Check if we can move left
        else if (y > 0 && maze[x][y - 1] != '#' && !visited[x][y - 1]) {
            y--;
            steps++;
        }
        // If we can't move in any direction, we're stuck
        else {
            printf("We're stuck!\n");
            return 1;
        }
    }

    // We reached the end position!
    printf("We found the exit!\n");
    printf("Total steps: %d\n", steps);

    return 0;
}