//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21

#define WALL 1
#define PATH 0

typedef struct {
    int x;
    int y;
} Position;

int maze[HEIGHT][WIDTH];

// Function to initialize the maze with walls
void init_maze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (y % 2 == 0 || x % 2 == 0) {
                maze[y][x] = WALL;
            } else {
                maze[y][x] = PATH;
            }
        }
    }
}

// Function to place paths in the maze using recursive backtracking
void carve_path(int x, int y) {
    int dir[4][2] = {{-2, 0}, {2, 0}, {0, -2}, {0, 2}};
    int randomDirection;

    // Shuffle directions
    for (int i = 0; i < 4; i++) {
        randomDirection = rand() % 4;
        int tempX = dir[i][0];
        int tempY = dir[i][1];
        dir[i][0] = dir[randomDirection][0];
        dir[i][1] = dir[randomDirection][1];
        dir[randomDirection][0] = tempX;
        dir[randomDirection][1] = tempY;
    }

    // Explore each direction
    for (int i = 0; i < 4; i++) {
        int newX = x + dir[i][0];
        int newY = y + dir[i][1];

        if (newX > 0 && newY > 0 && newX < WIDTH && newY < HEIGHT && maze[newY][newX] == PATH) {
            maze[y + (newY - y) / 2][x + (newX - x) / 2] = PATH; // Carve a path
            carve_path(newX, newY);
        }
    }
}

// Function to display the maze
void display_maze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (maze[y][x] == WALL) {
                printf("■ ");
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
}

// Function to generate the maze
void generate_maze() {
    srand(time(NULL));
    init_maze();
    carve_path(1, 1); // Start carving from (1,1)
}

int main() {
    generate_maze();
    display_maze();
    return 0;
}