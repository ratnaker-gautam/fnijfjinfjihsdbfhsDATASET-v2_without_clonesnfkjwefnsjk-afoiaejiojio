//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define HEIGHT 20
#define WIDTH 40

void initialize(char world[HEIGHT][WIDTH]);
void display(char world[HEIGHT][WIDTH]);
void update(char world[HEIGHT][WIDTH]);
int countNeighbors(char world[HEIGHT][WIDTH], int x, int y);

int main() {
    char world[HEIGHT][WIDTH];

    printf("Welcome to Conway's Game of Life!\n");
    printf("Use this simple program to explore the wonders of cellular automata.\n");

    initialize(world);
    display(world);

    while (1) {
        printf("\nPress Enter to evolve the world or Ctrl+C to exit.\n");
        getchar();
        update(world);
        display(world);
        usleep(500000); // Sleep for half a second.
    }

    return 0;
}

void initialize(char world[HEIGHT][WIDTH]) {
    // Cleans the world grid
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            world[i][j] = ' ';
        }
    }

    // Set up an initial pattern, a Glider
    world[1][0] = '*';
    world[2][1] = '*';
    world[0][2] = '*';
    world[1][2] = '*';
    world[2][2] = '*';

    printf("Initialized the world with a Glider!\n");
}

void display(char world[HEIGHT][WIDTH]) {
    // Clear the console
    printf("\033[H\033[J");
    
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", world[i][j]);
        }
        printf("\n");
    }
}

void update(char world[HEIGHT][WIDTH]) {
    char newWorld[HEIGHT][WIDTH];

    // Calculate the new state of each cell
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int liveNeighbors = countNeighbors(world, i, j);
            if (world[i][j] == '*' && (liveNeighbors < 2 || liveNeighbors > 3)) {
                newWorld[i][j] = ' '; // Cell dies
            } else if (world[i][j] == ' ' && liveNeighbors == 3) {
                newWorld[i][j] = '*'; // Cell comes to life
            } else {
                newWorld[i][j] = world[i][j]; // Stay the same
            }
        }
    }

    // Copy the new world into the original world
    memcpy(world, newWorld, sizeof(char) * HEIGHT * WIDTH);
}

int countNeighbors(char world[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    // Check all 8 neighbors
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue; // Skip the cell itself
            int newX = x + i;
            int newY = y + j;
            // Ensure we are within bounds
            if (newX >= 0 && newX < HEIGHT && newY >= 0 && newY < WIDTH) {
                if (world[newX][newY] == '*') {
                    count++;
                }
            }
        }
    }
    return count;
}