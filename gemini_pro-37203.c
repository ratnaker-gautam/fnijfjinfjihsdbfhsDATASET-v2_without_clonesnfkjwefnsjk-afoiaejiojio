//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 21

int maze[HEIGHT][WIDTH];

int main() {
    srand(time(NULL));

    // Initialize the maze to all walls
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            maze[y][x] = 1;
        }
    }

    // Create the starting point
    int startX = rand() % WIDTH;
    int startY = rand() % HEIGHT;
    maze[startY][startX] = 0;

    // Create the ending point
    int endX = rand() % WIDTH;
    int endY = rand() % HEIGHT;
    maze[endY][endX] = 0;

    // Create the maze using a recursive backtracker algorithm
    int visited[HEIGHT][WIDTH];
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            visited[y][x] = 0;
        }
    }
    backtrack(startX, startY, visited);

    // Print the maze
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (maze[y][x] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }

    return 0;
}

void backtrack(int x, int y, int visited[HEIGHT][WIDTH]) {
    visited[y][x] = 1;

    // Choose a random direction to go
    int directions[4] = {0, 1, 2, 3};
    for (int i = 0; i < 4; i++) {
        int index = rand() % 4;
        int temp = directions[i];
        directions[i] = directions[index];
        directions[index] = temp;
    }

    // Try each direction in the random order
    for (int i = 0; i < 4; i++) {
        int newX = x;
        int newY = y;

        switch (directions[i]) {
            case 0:
                newX--;
                break;
            case 1:
                newY++;
                break;
            case 2:
                newX++;
                break;
            case 3:
                newY--;
                break;
        }

        // If the new position is in bounds and not visited, go there
        if (newX >= 0 && newX < WIDTH && newY >= 0 && newY < HEIGHT && visited[newY][newX] == 0) {
            maze[newY][newX] = 0;
            backtrack(newX, newY, visited);
        }
    }
}