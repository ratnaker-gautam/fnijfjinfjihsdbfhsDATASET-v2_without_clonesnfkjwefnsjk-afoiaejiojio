//MISTRAL-7B DATASET v1.0 Category: Percolation Simulator ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define SIZE 10
#define SQUARE_SIZE (SIZE * SIZE)
#define GRID_SIZE ((SIZE + 1) * (SIZE + 1))

typedef struct {
    int id;
    bool open;
} Cell;

Cell grid[GRID_SIZE];

void initGrid() {
    int i, j;

    for (i = 0; i < GRID_SIZE; i++) {
        grid[i].id = i;
        grid[i].open = false;
    }
}

bool isValid(int x, int y) {
    if (x >= 0 && x < SIZE && y >= 0 && y < SIZE) {
        return true;
    }
    return false;
}

void printGrid(char fill) {
    int i, j;

    for (i = 0; i <= SIZE; i++) {
        for (j = 0; j <= SIZE; j++) {
            printf("%c", fill);
        }
        printf(" |");

        for (j = 0; j < SIZE; j++) {
            int pos = i * (SIZE + 1) + j;
            if (grid[pos].open) {
                printf(" O");
            } else {
                printf(" . ");
            }
        }

        printf("\n");
    }
}

void openSite(int x, int y) {
    if (isValid(x, y)) {
        int pos = x * (SIZE + 1) + y;
        if (!grid[pos].open) {
            grid[pos].open = true;

            if (x > 0 && grid[pos - (SIZE + 1)].open) {
                openSite(x - 1, y);
            }

            if (x < SIZE && grid[pos + (SIZE + 1)].open) {
                openSite(x + 1, y);
            }

            if (y > 0 && grid[pos - 1].open) {
                openSite(x, y - 1);
            }

            if (y < SIZE && grid[pos + 1].open) {
                openSite(x, y + 1);
            }
        }
    }
}

bool isFull(int x, int y) {
    if (isValid(x, y)) {
        int pos = x * (SIZE + 1) + y;
        return grid[pos].open;
    }
    return false;
}

int main() {
    int i, j, randomX, randomY;

    srand(time(NULL));

    initGrid();
    printf("Initial State\n");
    printGrid('.');

    // Open a random site to start the percolation process
    do {
        randomX = rand() % SIZE;
        randomY = rand() % SIZE;
    } while (isFull(randomX, randomY));

    openSite(randomX, randomY);

    printf("\nCheerful Percolation Results:\n");
    printGrid('O');

    for (i = 0; i < 10; i++) {
        int x, y;

        do {
            randomX = rand() % SIZE;
            randomY = rand() % SIZE;
        } while (!isFull(randomX, randomY));

        printf("\nOpening site %d,%d...\n", randomX, randomY);
        openSite(randomX, randomY);
        printGrid('O');
    }

    return 0;
}