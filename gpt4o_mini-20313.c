//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21

// Directions: right, down, left, up
const int dir[4][2] = {{0, 2}, {2, 0}, {0, -2}, {-2, 0}};

void initializeMaze(char maze[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i % 2 == 1 && j % 2 == 1) {
                maze[i][j] = ' ';
            } else {
                maze[i][j] = '#';
            }
        }
    }
}

void printMaze(char maze[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(maze[i][j]);
        }
        putchar('\n');
    }
}

void generateMaze(char maze[HEIGHT][WIDTH], int x, int y) {
    int directions[4] = {0, 1, 2, 3};
    
    // Randomize direction order
    for (int i = 0; i < 4; i++) {
        int j = rand() % (4 - i) + i;
        int temp = directions[i];
        directions[i] = directions[j];
        directions[j] = temp;
    }
    
    for (int i = 0; i < 4; i++) {
        int nx = x + dir[directions[i]][0];
        int ny = y + dir[directions[i]][1];
        
        if (nx > 0 && nx < HEIGHT && ny > 0 && ny < WIDTH && maze[nx][ny] == '#') {
            maze[x + dir[directions[i]][0] / 2][y + dir[directions[i]][1] / 2] = ' ';
            maze[nx][ny] = ' ';
            generateMaze(maze, nx, ny);
        }
    }
}

int main() {
    char maze[HEIGHT][WIDTH];
    srand(time(NULL)); // Seed the random number generator

    initializeMaze(maze);
    generateMaze(maze, 1, 1);

    // Add entry and exit points
    maze[1][0] = ' '; // Entry
    maze[HEIGHT - 2][WIDTH - 1] = ' '; // Exit

    printf("Generated Maze:\n");
    printMaze(maze);

    return 0;
}