//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21

typedef struct {
    int x, y;
} Point;

void initializeMaze(char maze[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            maze[y][x] = '#'; // Set walls
        }
    }
}

void printMaze(char maze[HEIGHT][WIDTH]) {
    system("clear"); // Clear the terminal
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", maze[y][x]);
        }
        printf("\n");
    }
}

int isValidMove(int x, int y, char maze[HEIGHT][WIDTH]) {
    if (x < 1 || x >= WIDTH - 1 || y < 1 || y >= HEIGHT - 1) return 0;
    return (maze[y][x] == '#') && (maze[y-1][x] == '#' || maze[y+1][x] == '#' || maze[y][x-1] == '#' || maze[y][x+1] == '#');
}

void digMaze(int x, int y, char maze[HEIGHT][WIDTH]) {
    maze[y][x] = ' '; // Create a path
    Point directions[4] = {
        { 2, 0 }, // Right
        { -2, 0 }, // Left
        { 0, 2 }, // Down
        { 0, -2 }  // Up
    };
    
    // Shuffle directions
    for (int i = 0; i < 4; i++) {
        int j = rand() % 4;
        Point temp = directions[i];
        directions[i] = directions[j];
        directions[j] = temp;
    }

    for (int i = 0; i < 4; i++) {
        int newX = x + directions[i].x;
        int newY = y + directions[i].y;
        if (isValidMove(newX, newY, maze)) {
            maze[y + directions[i].y / 2][x + directions[i].x / 2] = ' '; // Dig a path between
            digMaze(newX, newY, maze); // Recurse
        }
    }
}

int main() {
    srand(time(NULL));
    
    char maze[HEIGHT][WIDTH];
    initializeMaze(maze);
    
    // Start at a random position
    int startX = 1 + 2 * (rand() % (WIDTH / 2));
    int startY = 1 + 2 * (rand() % (HEIGHT / 2));
    
    digMaze(startX, startY, maze);
    printMaze(maze);
    
    return 0;
}