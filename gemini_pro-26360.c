//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

bool world[1000000];
int width, height;

void initWorld() {
    for (int i = 0; i < width * height; i++) {
        world[i] = rand() % 2;
    }
}

void displayWorld() {
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            printf("%c", world[i * width + j] ? '*' : ' ');
        }
        printf("\n");
    }
}

int countNeighbours(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue;
            if (x + i >= 0 && x + i < width && y + j >= 0 && y + j < height) {
                count += world[(y + j) * width + (x + i)];
            }
        }
    }
    return count;
}

void updateWorld() {
    bool newWorld[width * height];
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            int neighbours = countNeighbours(j, i);
            if (world[i * width + j]) {
                newWorld[i * width + j] = neighbours == 2 || neighbours == 3;
            } else {
                newWorld[i * width + j] = neighbours == 3;
            }
        }
    }
    for (int i = 0; i < width * height; i++) {
        world[i] = newWorld[i];
    }
}

int main() {
    width = 100;
    height = 100;
    initWorld();
    while (true) {
        displayWorld();
        updateWorld();
        getchar();
    }
    return 0;
}