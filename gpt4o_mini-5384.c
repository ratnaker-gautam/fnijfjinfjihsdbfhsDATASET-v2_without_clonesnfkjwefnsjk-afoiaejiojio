//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10

typedef struct {
    int x;
    int y;
} Position;

char maze[HEIGHT][WIDTH];

// Direction vectors
int dx[4] = {1, 0, -1, 0};
int dy[4] = {0, 1, 0, -1};

// Function prototypes
void initializeMaze();
void generateMaze(Position pos);
void printMaze();
int isValidMove(int x, int y);

int main() {
    srand(time(NULL)); // Seed the random number generator

    initializeMaze(); // Initialize maze to walls
    Position start = {1, 1}; // Starting position
    generateMaze(start); // Start maze generation
    printMaze(); // Print the generated maze

    return 0;
}

void initializeMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            maze[y][x] = '#'; // Fill the maze with walls
        }
    }
}

void generateMaze(Position pos) {
    maze[pos.y][pos.x] = ' '; // Carve out the path
    
    // Shuffle the directions to create random paths
    for (int i = 0; i < 4; i++) {
        int r = rand() % 4; // Randomly select a direction
        int tmp_x = dx[i];
        int tmp_y = dy[i];
        dx[i] = dx[r];
        dy[i] = dy[r];
        dx[r] = tmp_x;
        dy[r] = tmp_y;
    }

    // Explore each direction
    for (int i = 0; i < 4; i++) {
        int newX = pos.x + dx[i] * 2;
        int newY = pos.y + dy[i] * 2;

        if (isValidMove(newX, newY)) {
            maze[pos.y + dy[i]][pos.x + dx[i]] = ' '; // Carve between
            generateMaze((Position){newX, newY}); // Recurse
        }
    }
}

int isValidMove(int x, int y) {
    // Check if the new position will stay within bounds and is a wall
    if (x < 1 || x >= WIDTH - 1 || y < 1 || y >= HEIGHT - 1) return 0;
    if (maze[y][x] == ' ') return 0; // Already carved out
    return 1; // Valid position to carve
}

void printMaze() {
    printf("####################\n");
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(maze[y][x]); // Print each character of the maze
        }
        putchar('\n'); // New line after each row
    }
    printf("####################\n");
}