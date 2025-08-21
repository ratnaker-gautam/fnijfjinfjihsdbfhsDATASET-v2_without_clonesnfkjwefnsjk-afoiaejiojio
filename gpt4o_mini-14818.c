//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20

char grid[HEIGHT][WIDTH];
char newGrid[HEIGHT][WIDTH];

void initializeGrid() {
    srand(time(NULL));
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            grid[y][x] = (rand() % 2) ? 'O' : ' ';
        }
    }
}

void printGrid() {
    system("clear"); // use clear for Linux
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", grid[y][x]);
        }
        printf("\n");
    }
}

int countNeighbors(int y, int x) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue; // skip self
            int ny = (y + i + HEIGHT) % HEIGHT; // wrap around vertically
            int nx = (x + j + WIDTH) % WIDTH;   // wrap around horizontally
            count += (grid[ny][nx] == 'O') ? 1 : 0;
        }
    }
    return count;
}

void updateGrid() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int neighbors = countNeighbors(y, x);
            if (grid[y][x] == 'O') {
                if (neighbors < 2 || neighbors > 3)
                    newGrid[y][x] = ' '; // dies
                else
                    newGrid[y][x] = 'O'; // lives
            } else {
                if (neighbors == 3)
                    newGrid[y][x] = 'O'; // becomes alive
                else
                    newGrid[y][x] = ' '; // stays dead
            }
        }
    }
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            grid[y][x] = newGrid[y][x];
        }
    }
}

int main() {
    initializeGrid();
    while (true) {
        printGrid();
        updateGrid();
        usleep(200000); // sleep for 200ms
    }
    return 0;
}