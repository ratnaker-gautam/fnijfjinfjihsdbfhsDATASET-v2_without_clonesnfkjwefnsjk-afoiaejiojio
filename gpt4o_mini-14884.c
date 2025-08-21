//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21

// Directions for movement: right, down, left, up
const int dx[] = {1, 0, -1, 0};
const int dy[] = {0, 1, 0, -1};

// Representation of the maze
char maze[HEIGHT][WIDTH];

// Cell visited tracker
int visited[HEIGHT][WIDTH];

// Function to generate the maze using a depth-first search algorithm
void generateMaze(int x, int y) {
    visited[y][x] = 1;

    // Create a random order of directions
    int directions[4] = {0, 1, 2, 3};
    for (int i = 0; i < 4; i++) {
        int j = rand() % 4;
        int temp = directions[i];
        directions[i] = directions[j];
        directions[j] = temp;
    }

    // Explore each direction
    for (int i = 0; i < 4; i++) {
        int dir = directions[i];
        int nx = x + dx[dir] * 2;
        int ny = y + dy[dir] * 2;

        // Check if the new coordinates are within bounds and not visited
        if (nx > 0 && nx < WIDTH - 1 && ny > 0 && ny < HEIGHT - 1 && !visited[ny][nx]) {
            maze[y + dy[dir]][x + dx[dir]] = ' ';
            generateMaze(nx, ny);
        }
    }
}

// Function to initialize the maze
void initializeMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x % 2 == 1 && y % 2 == 1) {
                maze[y][x] = ' ';
                visited[y][x] = 0;
            } else {
                maze[y][x] = '#';
                visited[y][x] = 1;
            }
        }
    }
    // Mark the entrance and exit
    maze[1][0] = ' ';      // entrance
    maze[HEIGHT - 2][WIDTH - 1] = ' '; // exit
}

// Function to display the maze in the console
void displayMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", maze[y][x]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    initializeMaze();
    generateMaze(1, 1); // Start generating the maze from (1, 1)

    displayMaze(); // Display the completed maze

    return 0;
}