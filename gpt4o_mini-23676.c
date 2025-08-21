//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21

#define WALL '#'
#define PATH ' '
#define START 'S'
#define END 'E'

char maze[HEIGHT][WIDTH];

void initializeMaze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i % 2 == 0 || j % 2 == 0) {
                maze[i][j] = WALL; // Create walls
            } else {
                maze[i][j] = PATH; // Create paths
            }
        }
    }
}

void carvePath(int x, int y) {
    int dir[4][2] = {
        {2, 0}, // Move down
        {-2, 0}, // Move up
        {0, 2}, // Move right
        {0, -2} // Move left
    };
    // Shuffle directions
    for (int i = 0; i < 4; i++) {
        int j = rand() % 4;
        int temp_x = dir[i][0];
        int temp_y = dir[i][1];
        dir[i][0] = dir[j][0];
        dir[i][1] = dir[j][1];
        dir[j][0] = temp_x;
        dir[j][1] = temp_y;
    }
    
    for (int i = 0; i < 4; i++) {
        int nx = x + dir[i][0];
        int ny = y + dir[i][1];
        if (nx > 0 && ny > 0 && 
            nx < HEIGHT && ny < WIDTH && 
            maze[nx][ny] == PATH) {
            maze[x + dir[i][0] / 2][y + dir[i][1] / 2] = PATH; // Carve passage
            carvePath(nx, ny); // Recur
        }
    }
}

void placeStartEnd() {
    maze[1][1] = START; // Start point
    maze[HEIGHT - 2][WIDTH - 2] = END; // Endpoint
}

void printMaze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(maze[i][j]);
        }
        putchar('\n');
    }
}

int main() {
    srand(time(NULL)); // Seed random number generator
    
    initializeMaze();
    carvePath(1, 1); // Start carving from (1,1)
    placeStartEnd();
    
    printf("Generated Maze:\n");
    printMaze();
    
    return 0;
}