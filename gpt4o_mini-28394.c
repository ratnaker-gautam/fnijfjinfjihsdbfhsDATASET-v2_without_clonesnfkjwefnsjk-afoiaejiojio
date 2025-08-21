//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10

#define WALL '#'
#define PATH ' '

typedef struct {
    int x;
    int y;
} Position;

void initializeMaze(char maze[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i % 2 == 0 || j % 2 == 0) {
                maze[i][j] = WALL; // Create walls
            } else {
                maze[i][j] = PATH; // Create path spaces
            }
        }
    }
}

void carvePath(char maze[HEIGHT][WIDTH], int x, int y) {
    int directions[4][2] = { {0, 2}, {2, 0}, {0, -2}, {-2, 0} }; // Down, Right, Up, Left
    shuffleDirections(directions);
    
    for (int i = 0; i < 4; i++) {
        int nx = x + directions[i][0];
        int ny = y + directions[i][1];

        if (nx > 0 && ny > 0 && nx < WIDTH && ny < HEIGHT && maze[ny][nx] == PATH) {
            maze[y + directions[i][0]/2][x + directions[i][1]/2] = PATH; // Carve path
            carvePath(maze, nx, ny);
        }
    }
}

// Function to shuffle array for random directions 
void shuffleDirections(int directions[4][2]) {
    for (int i = 3; i > 0; i--) {
        int randIndex = rand() % (i + 1);
        int temp[2] = { directions[i][0], directions[i][1] };
        directions[i][0] = directions[randIndex][0];
        directions[i][1] = directions[randIndex][1];
        directions[randIndex][0] = temp[0];
        directions[randIndex][1] = temp[1];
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

int main() {
    srand(time(NULL)); // Seed the random number generator
    char maze[HEIGHT][WIDTH];

    initializeMaze(maze);
    carvePath(maze, 1, 1); // Start carving paths from (1, 1)

    printf("Welcome to the Enchanted Maze!\n");
    printf("Here lies the maze, will you find the exit?\n\n");
    printMaze(maze);

    return 0;
}