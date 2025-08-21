//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21
#define WALL '#'
#define PATH ' '

typedef struct {
    int x, y;
} Position;

void initializeMaze(char maze[HEIGHT][WIDTH]);
void printMaze(char maze[HEIGHT][WIDTH]);
void generateMaze(char maze[HEIGHT][WIDTH], Position start);
int isValidMove(char maze[HEIGHT][WIDTH], Position pos);
void carvePath(char maze[HEIGHT][WIDTH], Position current);

int main() {
    srand(time(NULL));
    
    char maze[HEIGHT][WIDTH];
    initializeMaze(maze);
    Position start = {1, 1}; // Starting position
    generateMaze(maze, start);
    
    printMaze(maze);
    return 0;
}

void initializeMaze(char maze[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            maze[y][x] = WALL; // Fill with walls
        }
    }
}

void printMaze(char maze[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(maze[y][x]); // Print each character
        }
        putchar('\n');
    }
}

void generateMaze(char maze[HEIGHT][WIDTH], Position start) {
    maze[start.y][start.x] = PATH; // Start position as path
    carvePath(maze, start);
}

void carvePath(char maze[HEIGHT][WIDTH], Position current) {
    int directions[4][2] = {
        {0, -2}, // Up
        {2, 0},  // Right
        {0, 2},  // Down
        {-2, 0}  // Left
    };

    // Shuffle directions for randomness
    for (int i = 0; i < 4; i++) {
        int j = rand() % 4;
        int temp_x = directions[i][0];
        int temp_y = directions[i][1];
        directions[i][0] = directions[j][0];
        directions[i][1] = directions[j][1];
        directions[j][0] = temp_x;
        directions[j][1] = temp_y;
    }

    for (int i = 0; i < 4; i++) {
        Position next;
        next.x = current.x + directions[i][0];
        next.y = current.y + directions[i][1];

        if (isValidMove(maze, next)) {
            maze[current.y + directions[i][1] / 2][current.x + directions[i][0] / 2] = PATH; // Carve the path
            maze[next.y][next.x] = PATH; // Mark next position as a path
            carvePath(maze, next); // Recur for the next position
        }
    }
}

int isValidMove(char maze[HEIGHT][WIDTH], Position pos) {
    return (pos.x > 0 && pos.x < WIDTH && pos.y > 0 && pos.y < HEIGHT && maze[pos.y][pos.x] == WALL);
}