//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21

// Directions: (row_offset, col_offset)
int directions[4][2] = {
    {0, 2},   // Down
    {0, -2},  // Up
    {2, 0},   // Right
    {-2, 0}   // Left
};

char maze[HEIGHT][WIDTH];

// Function to initialize the maze with walls
void initializeMaze() {
    for (int r = 0; r < HEIGHT; r++) {
        for (int c = 0; c < WIDTH; c++) {
            maze[r][c] = '#'; // Wall
        }
    }
}

// Check if the cell is within bounds
int isValid(int row, int col) {
    return (row > 0 && row < HEIGHT && col > 0 && col < WIDTH);
}

// Function to generate the maze using DFS
void generateMaze(int row, int col) {
    maze[row][col] = ' '; // Passage
    int randOrder[4] = {0, 1, 2, 3};

    // Shuffle directions
    for (int i = 0; i < 4; i++) {
        int j = rand() % 4;
        int temp = randOrder[i];
        randOrder[i] = randOrder[j];
        randOrder[j] = temp;
    }

    for (int i = 0; i < 4; i++) {
        int newRow = row + directions[randOrder[i]][0];
        int newCol = col + directions[randOrder[i]][1];

        if (isValid(newRow, newCol) && maze[newRow][newCol] == '#') {
            maze[row + directions[randOrder[i]][0] / 2][col + directions[randOrder[i]][1] / 2] = ' '; // Remove wall
            generateMaze(newRow, newCol);
        }
    }
}

// Display the maze to the console
void displayMaze() {
    for (int r = 0; r < HEIGHT; r++) {
        for (int c = 0; c < WIDTH; c++) {
            printf("%c", maze[r][c]);
        }
        printf("\n");
    }
}

// Main function
int main() {
    srand(time(NULL));
    
    initializeMaze();
    generateMaze(1, 1);
    
    printf("Generated Maze:\n");
    displayMaze();

    return 0;
}