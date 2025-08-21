//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10

#define WALL '#'
#define PATH ' '

char maze[HEIGHT][WIDTH];

// Function to initialize the maze
void initializeMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x % 2 == 0 || y % 2 == 0) {
                maze[y][x] = WALL; // Create walls
            } else {
                maze[y][x] = PATH; // Create paths
            }
        }
    }
}

// Function to display the maze
void displayMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", maze[y][x]);
        }
        printf("\n");
    }
}

// Function to generate the maze using depth-first search
void generateMaze(int x, int y) {
    int dx[] = {2, -2, 0, 0};
    int dy[] = {0, 0, 2, -2};
    int randomOrder[4] = {0, 1, 2, 3};

    // Random shuffle the directions
    for (int i = 3; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = randomOrder[i];
        randomOrder[i] = randomOrder[j];
        randomOrder[j] = temp;
    }

    for (int i = 0; i < 4; i++) {
        int dir = randomOrder[i];
        int nx = x + dx[dir];
        int ny = y + dy[dir];

        if (nx > 0 && nx < WIDTH && ny > 0 && ny < HEIGHT && maze[ny][nx] == PATH) {
            maze[y + dy[dir]/2][x + dx[dir]/2] = PATH; // Create a path
            generateMaze(nx, ny);
        }
    }
}

int main() {
    srand(time(NULL)); // Seed random number generator
    initializeMaze();   // Initialize maze with walls and paths
    generateMaze(1, 1); // Start generating from (1,1)
    
    // Display the generated maze
    displayMaze();

    return 0;
}