//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define WALL 1
#define PATH 0

char maze[HEIGHT][WIDTH];

void initializeMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (y == 0 || y == HEIGHT - 1 || x == 0 || x == WIDTH - 1) {
                maze[y][x] = WALL;  // The walls are the diva of this maze!
            } else {
                maze[y][x] = (rand() % 4 == 0) ? WALL : PATH;
            }
        }
    }
}

void printMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (maze[y][x] == WALL) {
                printf("█"); // The Great Wall of Maze!
            } else {
                printf(" "); // The path of freedom (and snacks)!
            }
        }
        printf("\n");
    }
}

void makePath(int x, int y) {
    if (x < 1 || x >= WIDTH - 1 || y < 1 || y >= HEIGHT - 1 || maze[y][x] == PATH) {
        return; // Out of bounds or already a path, let's leave!
    }

    maze[y][x] = PATH; // Create a path like an artist with wild strokes!

    // Randomly choose to carve a path in one of four directions
    makePath(x + 1, y); // East (right)
    makePath(x - 1, y); // West (left)
    makePath(x, y + 1); // South (down)
    makePath(x, y - 1); // North (up)
}

void generateMaze() {
    srand(time(NULL)); // Seed the random number too – can’t have it running on dead batteries!
    initializeMaze();
    makePath(1, 1); // Start carving the cake!
}

int main() {
    printf("Welcome to the Maze of Eternal Confusion!\n");
    printf("Prepare thyself for a journey that may lead to snacks or perhaps just more walls...\n\n");
    
    generateMaze();
    printMaze();

    printf("\nCongrats! You just stared at confusion for %d seconds!\n", (int)(time(NULL) % 60));
    printf("Remember, if you see a wall in life, just - go around it!\n");
    printf("Feel free to erm... exit stage left...\n");

    return 0;
}