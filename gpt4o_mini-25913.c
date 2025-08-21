//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21

#define WALL '#'
#define PATH ' '

void initializeMaze(char maze[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i % 2 == 0 || j % 2 == 0) {
                maze[i][j] = WALL;  // Create walls for the maze
            } else {
                maze[i][j] = PATH;  // The path area
            }
        }
    }
}

void displayMaze(char maze[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

int isValidMove(int x, int y) {
    return (x > 0 && x < HEIGHT - 1 && y > 0 && y < WIDTH - 1);
}

void carvePath(char maze[HEIGHT][WIDTH], int x, int y) {
    int directions[4][2] = {{-2, 0}, {2, 0}, {0, -2}, {0, 2}};
    for (int i = 0; i < 4; i++) {
        int randDirection = rand() % 4;
        int tempX = directions[i][0];
        int tempY = directions[i][1];
        directions[i][0] = directions[randDirection][0];
        directions[i][1] = directions[randDirection][1];
        directions[randDirection][0] = tempX;
        directions[randDirection][1] = tempY;
    }

    for (int i = 0; i < 4; i++) {
        int nx = x + directions[i][0];
        int ny = y + directions[i][1];

        if (isValidMove(nx, ny) && maze[nx][ny] == PATH) {
            maze[nx][ny] = WALL; // Carve a path
            maze[x + directions[i][0] / 2][y + directions[i][1] / 2] = WALL; // Carve the wall between
            carvePath(maze, nx, ny);  // Recursive call
        }
    }
}

int main() {
    char maze[HEIGHT][WIDTH];

    srand(time(0));   // Seed random number generator
    initializeMaze(maze); // Setup initial maze structure

    carvePath(maze, 1, 1); // Start carving paths from (1,1)

    printf("\nGenerated Maze:\n\n");
    displayMaze(maze); // Display the generated maze

    // Shape-shifting representation
    printf("\nShape-shifting representation of the maze:\n\n");

    for (int round = 0; round < 3; round++) {
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                if (maze[i][j] == PATH) {
                    printf("  ");  // Display path as space
                } else if (round == 0) {
                    printf("%c ", maze[i][j]); // Original shape
                } else if (round == 1) {
                    printf("%c ", maze[i][j] == WALL ? '.' : ' '); // Different representation
                } else if (round == 2) {
                    printf("%c ", maze[i][j] == WALL ? '*' : ' '); // Another representation
                }
            }
            printf("\n");
        }
        printf("\n");
        sleep(1); // Pause for visual effect
    }
    
    return 0;
}