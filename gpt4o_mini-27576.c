//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21

// Directions for moving in the maze
const int directions[4][2] = {
    {0, 2},   // Down
    {0, -2},  // Up
    {2, 0},   // Right
    {-2, 0}   // Left
};

// Maze data structure
char maze[HEIGHT][WIDTH];

// Function Prototypes
void initializeMaze();
void printMaze();
void generateMaze(int x, int y);
int isValid(int x, int y);

int main() {
    srand(time(NULL));
    initializeMaze();
    generateMaze(1, 1);  // Start generating from (1, 1)
    printMaze();
    
    printf("As Sherlock Holmes, you must navigate through the maze to find the truth!\n");
    return 0;
}

void initializeMaze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i % 2 == 0 || j % 2 == 0) {
                maze[i][j] = '#'; // Walls
            } else {
                maze[i][j] = ' '; // Paths
            }
        }
    }
}

void printMaze() {
    system("clear"); // Clear screen
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

void generateMaze(int x, int y) {
    int shuffled[4] = {0, 1, 2, 3};
    
    // Shuffle directions
    for (int i = 0; i < 4; i++) {
        int j = rand() % 4;
        int temp = shuffled[i];
        shuffled[i] = shuffled[j];
        shuffled[j] = temp;
    }

    for (int i = 0; i < 4; i++) {
        int newX = x + directions[shuffled[i]][0];
        int newY = y + directions[shuffled[i]][1];

        if (isValid(newX, newY)) {
            maze[newX][newY] = ' '; // Create a path
            maze[x + directions[shuffled[i]][0] / 2][y + directions[shuffled[i]][1] / 2] = ' '; // Remove wall
            generateMaze(newX, newY); // Recursively generate the maze
        }
    }
}

int isValid(int x, int y) {
    return (x > 0 && x < HEIGHT && y > 0 && y < WIDTH && maze[x][y] == ' ');
}