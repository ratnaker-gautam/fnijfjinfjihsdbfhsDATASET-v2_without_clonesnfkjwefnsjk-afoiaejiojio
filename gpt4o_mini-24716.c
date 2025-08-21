//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20
#define WALL '#'
#define PATH ' '
#define VISITED '.'

void initializeMaze(char maze[HEIGHT][WIDTH]);
void printMaze(char maze[HEIGHT][WIDTH]);
void generateMaze(char maze[HEIGHT][WIDTH], int x, int y);
void solveMaze(char maze[HEIGHT][WIDTH], int x, int y);
void markVisited(char maze[HEIGHT][WIDTH], int x, int y);

int main() {
    char maze[HEIGHT][WIDTH];
    srand(time(NULL));  // Seed for random number generation
    
    printf("In the adventure of Sherlock Holmes, a maze awaits...\n\n");
    
    initializeMaze(maze);
    generateMaze(maze, 1, 1);
    printMaze(maze);

    printf("\nThe detective is now solving the maze...\n\n");
    solveMaze(maze, 1, 1);
    printMaze(maze);

    return 0;
}

void initializeMaze(char maze[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x % 2 == 0 || y % 2 == 0) {
                maze[y][x] = WALL;
            } else {
                maze[y][x] = PATH;
            }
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

void generateMaze(char maze[HEIGHT][WIDTH], int x, int y) {
    int dx[] = {2, -2, 0, 0}; // Possible movements in x-direction
    int dy[] = {0, 0, 2, -2}; // Possible movements in y-direction
    int dir, newX, newY;

    for (int i = 0; i < 4; i++) {
        dir = rand() % 4;
        newX = x + dx[dir];
        newY = y + dy[dir];
        
        // Check if new position is within bounds
        if (newX > 0 && newX < WIDTH && newY > 0 && newY < HEIGHT 
            && maze[newY][newX] == PATH) {
                maze[y + dy[dir] / 2][x + dx[dir] / 2] = PATH; // remove wall
                generateMaze(maze, newX, newY); // recursive call
        }
    }
}

void solveMaze(char maze[HEIGHT][WIDTH], int x, int y) {
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT || 
        maze[y][x] == WALL || maze[y][x] == VISITED) {
        return;  // Out of bounds or hit a wall or already visited
    }

    markVisited(maze, x, y); // Mark the current position as visited

    // Check for exit in the maze
    if (y == HEIGHT - 2 && x == WIDTH - 2) {
        printf("Sherlock has found the exit!\n");
        return;
    }

    // Try moving in each direction
    solveMaze(maze, x + 1, y); // Move right
    solveMaze(maze, x - 1, y); // Move left
    solveMaze(maze, x, y + 1); // Move down
    solveMaze(maze, x, y - 1); // Move up
}

void markVisited(char maze[HEIGHT][WIDTH], int x, int y) {
    maze[y][x] = VISITED; // Mark the position as visited
}