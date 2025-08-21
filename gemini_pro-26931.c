//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>

// Define the directions
#define UP 0
#define RIGHT 1
#define DOWN 2
#define LEFT 3

// Define the maze
int maze[10][10] = {
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 1, 1, 1, 1, 1, 1, 0, 1},
    {1, 0, 1, 0, 1, 0, 0, 0, 0, 1},
    {1, 0, 1, 0, 1, 0, 1, 1, 0, 1},
    {1, 0, 1, 0, 1, 0, 1, 0, 0, 1},
    {1, 0, 1, 0, 1, 0, 1, 0, 1, 1},
    {1, 0, 1, 0, 1, 0, 1, 1, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1}
};

// Define the path
int path[10][10];

// Find the path through the maze
int find_path(int x, int y, int direction) {
    // Check if we have reached the end of the maze
    if (x == 9 && y == 9) {
        return 1;
    }

    // Check if we can move in the given direction
    if (direction == UP && maze[x - 1][y] == 0) {
        path[x][y] = UP;
        if (find_path(x - 1, y, UP)) {
            return 1;
        }
    }
    if (direction == RIGHT && maze[x][y + 1] == 0) {
        path[x][y] = RIGHT;
        if (find_path(x, y + 1, RIGHT)) {
            return 1;
        }
    }
    if (direction == DOWN && maze[x + 1][y] == 0) {
        path[x][y] = DOWN;
        if (find_path(x + 1, y, DOWN)) {
            return 1;
        }
    }
    if (direction == LEFT && maze[x][y - 1] == 0) {
        path[x][y] = LEFT;
        if (find_path(x, y - 1, LEFT)) {
            return 1;
        }
    }

    // If we cannot move in the given direction, backtrack
    path[x][y] = -1;
    return 0;
}

// Print the path through the maze
void print_path() {
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            switch (path[i][j]) {
                case UP:
                    printf("↑");
                    break;
                case RIGHT:
                    printf("→");
                    break;
                case DOWN:
                    printf("↓");
                    break;
                case LEFT:
                    printf("←");
                    break;
                default:
                    printf("  ");
                    break;
            }
        }
        printf("\n");
    }
}

// Main function
int main() {
    // Find the path through the maze
    if (find_path(1, 1, UP)) {
        // Print the path
        print_path();
    } else {
        printf("No path found!\n");
    }

    return 0;
}