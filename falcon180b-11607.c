//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 50
#define NEIGHBOURS 8

int universe[HEIGHT][WIDTH];

void initialize() {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            universe[i][j] = rand() % 2;
        }
    }
}

void printUniverse() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%d ", universe[i][j]);
        }
        printf("\n");
    }
}

int countNeighbours(int x, int y) {
    int count = 0;
    int i, j;
    for (i = -1; i <= 1; i++) {
        for (j = -1; j <= 1; j++) {
            if ((i!= 0 || j!= 0) && universe[(y + i) % HEIGHT][(x + j) % WIDTH]) {
                count++;
            }
        }
    }
    return count;
}

void nextGeneration() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            int neighbours = countNeighbours(i, j);
            if (universe[i][j] == 1 && (neighbours < 2 || neighbours > 3)) {
                universe[i][j] = 0;
            } else if (universe[i][j] == 0 && neighbours == 3) {
                universe[i][j] = 1;
            }
        }
    }
}

int main() {
    initialize();
    while (1) {
        printUniverse();
        nextGeneration();
        printf("\nPress any key to continue...\n");
        fflush(stdin);
        getchar();
    }
    return 0;
}