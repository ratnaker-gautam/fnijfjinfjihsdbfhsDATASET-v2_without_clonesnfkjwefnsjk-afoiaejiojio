//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10

#define WALL '#'
#define PATH ' '

typedef struct {
    int x, y;
} Position;

char maze[HEIGHT][WIDTH];

void initializeMaze() {
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            maze[i][j] = WALL;
        }
    }

    // Create paths in maze
    for(int i = 1; i < HEIGHT - 1; i += 2) {
        for(int j = 1; j < WIDTH - 1; j += 2) {
            maze[i][j] = PATH; // empty space
            
            if (i + 1 < HEIGHT - 1) {
                maze[i + 1][j] = PATH; // create a vertical path from it
            }
            if (j + 1 < WIDTH - 1) {
                maze[i][j + 1] = PATH; // create a horizontal path from it
            }
        }
    }
}

void generateMaze(int x, int y) {
    int directions[4] = { 0, 1, 2, 3 }; // R, D, L, U
    for(int i = 0; i < 4; i++) {
        int j = rand() % 4;
        int temp = directions[i];
        directions[i] = directions[j];
        directions[j] = temp; // Shuffle directions
    }

    for(int i = 0; i < 4; i++) {
        switch (directions[i]) {
            case 0: // Right
                if (x + 2 < WIDTH - 1 && maze[y][x + 2] == WALL) {
                    maze[y][x + 1] = PATH; // clear path
                    generateMaze(x + 2, y);
                }
                break;
            case 1: // Down
                if (y + 2 < HEIGHT - 1 && maze[y + 2][x] == WALL) {
                    maze[y + 1][x] = PATH; // clear path
                    generateMaze(x, y + 2);
                }
                break;
            case 2: // Left
                if (x - 2 > 0 && maze[y][x - 2] == WALL) {
                    maze[y][x - 1] = PATH; // clear path
                    generateMaze(x - 2, y);
                }
                break;
            case 3: // Up
                if (y - 2 > 0 && maze[y - 2][x] == WALL) {
                    maze[y - 1][x] = PATH; // clear path
                    generateMaze(x, y - 2);
                }
                break;
        }
    }
}

void printMaze() {
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            putchar(maze[i][j]);
        }
        putchar('\n');
    }
}

int main() {
    // Seed the random number generator
    srand(time(0));
    
    // Initialize and generate the maze
    initializeMaze();
    generateMaze(1, 1);
    
    // Print the generated maze
    printMaze();
    
    return 0;
}