//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 40
#define DROPS 500
#define THRESHOLD 3

int field[HEIGHT][WIDTH];
int drops = 0;

void init_field() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            field[i][j] = 0;
        }
    }
}

void print_field() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (field[i][j] == 1) {
                printf("*");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int count_neighbors(int x, int y) {
    int count = 0;
    if (field[x - 1][y] == 1) {
        count++;
    }
    if (field[x + 1][y] == 1) {
        count++;
    }
    if (field[x][y - 1] == 1) {
        count++;
    }
    if (field[x][y + 1] == 1) {
        count++;
    }
    return count;
}

void percolate(int x, int y) {
    if (field[x][y] == 1) {
        drops++;
        field[x][y] = 0;
    }
}

int main() {
    srand(time(NULL));

    init_field();

    for (int i = 0; i < DROPS; i++) {
        int x = rand() % HEIGHT;
        int y = rand() % WIDTH;
        if (field[x][y] == 0) {
            field[x][y] = 1;
        }
    }

    while (drops < DROPS) {
        int x = rand() % HEIGHT;
        int y = rand() % WIDTH;
        if (field[x][y] == 1) {
            int neighbors = count_neighbors(x, y);
            if (neighbors >= THRESHOLD) {
                percolate(x, y);
            }
        }
    }

    print_field();

    return 0;
}