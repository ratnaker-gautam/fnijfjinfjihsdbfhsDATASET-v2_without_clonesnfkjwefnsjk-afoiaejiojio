//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 25
#define HEIGHT 25

int maze[HEIGHT][WIDTH];
int visited[HEIGHT][WIDTH];

void generateMaze() {
    int x, y;

    // Initialize the maze and visited arrays
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            maze[y][x] = 1;
            visited[y][x] = 0;
        }
    }

    // Set the starting point
    x = 0;
    y = 0;

    // Carve the maze
    while (!visited[HEIGHT - 1][WIDTH - 1]) {
        // Choose a random direction
        int direction = rand() % 4;

        // Move in the chosen direction
        switch (direction) {
            case 0:  // Up
                if (y > 0 && !visited[y - 1][x]) {
                    maze[y - 1][x] = 0;
                    visited[y - 1][x] = 1;
                    y--;
                }
                break;
            case 1:  // Right
                if (x < WIDTH - 1 && !visited[y][x + 1]) {
                    maze[y][x + 1] = 0;
                    visited[y][x + 1] = 1;
                    x++;
                }
                break;
            case 2:  // Down
                if (y < HEIGHT - 1 && !visited[y + 1][x]) {
                    maze[y + 1][x] = 0;
                    visited[y + 1][x] = 1;
                    y++;
                }
                break;
            case 3:  // Left
                if (x > 0 && !visited[y][x - 1]) {
                    maze[y][x - 1] = 0;
                    visited[y][x - 1] = 1;
                    x--;
                }
                break;
        }
    }
}

void printMaze() {
    int x, y;

    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            if (maze[y][x] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Generate the maze
    generateMaze();

    // Print the maze
    printMaze();

    return 0;
}