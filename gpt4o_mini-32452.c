//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10

typedef struct {
    int x;
    int y;
} Point;

// Function prototypes
void initializeMaze(char maze[HEIGHT][WIDTH]);
void generateMaze(char maze[HEIGHT][WIDTH]);
void printMaze(char maze[HEIGHT][WIDTH]);
void createPath(char maze[HEIGHT][WIDTH], int x, int y);
int isValidMove(char maze[HEIGHT][WIDTH], int x, int y);
void shuffle(int *array, size_t n);

// Directions for moving in the maze
const Point directions[4] = {
    {2, 0},   // Move east
    {-2, 0},  // Move west
    {0, 2},   // Move south
    {0, -2}   // Move north
};

int main() {
    char maze[HEIGHT][WIDTH];

    srand(time(NULL));
    initializeMaze(maze);
    generateMaze(maze);
    printMaze(maze);
    
    return 0;
}

void initializeMaze(char maze[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            maze[y][x] = '#'; // Fill the maze with walls
        }
    }
}

void generateMaze(char maze[HEIGHT][WIDTH]) {
    // Start from a random point
    int startX = (rand() % (WIDTH / 2)) * 2 + 1;
    int startY = (rand() % (HEIGHT / 2)) * 2 + 1;

    createPath(maze, startX, startY);
}

void createPath(char maze[HEIGHT][WIDTH], int x, int y) {
    maze[y][x] = ' '; // Mark the current position as a path

    // Create an array to hold the directions
    int indexes[4] = {0, 1, 2, 3};
    shuffle(indexes, 4); // Shuffle the directions

    for (int i = 0; i < 4; i++) {
        int direction = indexes[i];
        int newX = x + directions[direction].x;
        int newY = y + directions[direction].y;

        if (isValidMove(maze, newX, newY)) {
            maze[y + directions[direction].y / 2][x + directions[direction].x / 2] = ' '; // Remove wall
            createPath(maze, newX, newY);
        }
    }
}

int isValidMove(char maze[HEIGHT][WIDTH], int x, int y) {
    // Check if the new position is within bounds and is a wall
    return (x > 0 && x < WIDTH - 1 && y > 0 && y < HEIGHT - 1 && maze[y][x] == '#');
}

void shuffle(int *array, size_t n) {
    // Simple Fisher-Yates shuffle
    if (n > 1) {
        for (size_t i = 0; i < n - 1; i++) {
            size_t j = i + rand() / (RAND_MAX / (n - i) + 1);
            int temp = array[j];
            array[j] = array[i];
            array[i] = temp;
        }
    }
}

void printMaze(char maze[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(maze[y][x]);
        }
        putchar('\n');
    }
}