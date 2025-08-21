//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define W 20
#define H 20

char grid[H][W];
char newGrid[H][W];

void init() {
    for (int y = 0; y < H; y++) {
        for (int x = 0; x < W; x++) {
            grid[y][x] = rand() % 2 ? '*' : ' ';
        }
    }
}

void print() {
    system("clear");
    for (int y = 0; y < H; y++) {
        for (int x = 0; x < W; x++) {
            putchar(grid[y][x]);
        }
        putchar('\n');
    }
}

int countNeighbors(int y, int x) {
    int count = 0;
    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            if (dx == 0 && dy == 0) continue; // Skip the cell itself
            int ny = (y + dy + H) % H; // Wrap around vertically
            int nx = (x + dx + W) % W; // Wrap around horizontally
            count += (grid[ny][nx] == '*');
        }
    }
    return count;
}

void update() {
    for (int y = 0; y < H; y++) {
        for (int x = 0; x < W; x++) {
            int neighbors = countNeighbors(y, x);
            newGrid[y][x] = grid[y][x];

            if (grid[y][x] == '*' && (neighbors < 2 || neighbors > 3)) {
                newGrid[y][x] = ' ';
            } else if (grid[y][x] == ' ' && neighbors == 3) {
                newGrid[y][x] = '*';
            }
        }
    }
    for (int y = 0; y < H; y++) {
        for (int x = 0; x < W; x++) {
            grid[y][x] = newGrid[y][x];
        }
    }
}

int main() {
    srand(time(NULL));
    init();
    while (1) {
        print();
        update();
        usleep(100000); // Delay for 100ms
    }
    return 0;
}