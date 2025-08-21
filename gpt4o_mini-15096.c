//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 40
#define WALL '#'
#define PATH ' '

typedef struct {
    int x, y;
} Point;

void initMaze(char maze[HEIGHT][WIDTH]);
void carveMaze(char maze[HEIGHT][WIDTH], Point current);
void printMaze(char maze[HEIGHT][WIDTH]);
int isValidMove(int x, int y, char maze[HEIGHT][WIDTH]);
void shuffleDirections(Point directions[], int size);

int main() {
    srand(time(NULL)); // Initialize random seed
    char maze[HEIGHT][WIDTH];

    initMaze(maze);    // Initialize the maze
    carveMaze(maze, (Point){1, 1}); // Start carving from (1, 1)
    printMaze(maze);   // Print the generated maze

    return 0;
}

// Function to initialize the maze with walls
void initMaze(char maze[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = WALL; // Fill the maze with walls
        }
    }
}

// Function to carve paths in the maze using depth-first search
void carveMaze(char maze[HEIGHT][WIDTH], Point current) {
    maze[current.y][current.x] = PATH; // Mark the current cell as a path

    Point directions[4] = {
        {0, 2},  // Move down
        {2, 0},  // Move right
        {0, -2}, // Move up
        {-2, 0}  // Move left
    };

    shuffleDirections(directions, 4); // Randomly shuffle directions

    for (int i = 0; i < 4; i++) {
        Point next = { current.x + directions[i].x, current.y + directions[i].y };

        if (isValidMove(next.x, next.y, maze)) {
            maze[current.y + (directions[i].y / 2)][current.x + (directions[i].x / 2)] = PATH; // Carve path
            carveMaze(maze, next); // Recur for the next cell
        }
    }
}

// Function to check if a move is valid
int isValidMove(int x, int y, char maze[HEIGHT][WIDTH]) {
    return (x > 0 && x < WIDTH && y > 0 && y < HEIGHT && maze[y][x] == WALL);
}

// Function to print the maze to the console
void printMaze(char maze[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(maze[i][j]); // Print each character of the maze
        }
        putchar('\n'); // Newline after each row
    }
}

// Function to shuffle the directions array for randomization
void shuffleDirections(Point directions[], int size) {
    for (int i = size - 1; i > 0; i--) {
        int j = rand() % (i + 1); // Pick a random index
        Point temp = directions[i]; // Swap
        directions[i] = directions[j];
        directions[j] = temp;
    }
}