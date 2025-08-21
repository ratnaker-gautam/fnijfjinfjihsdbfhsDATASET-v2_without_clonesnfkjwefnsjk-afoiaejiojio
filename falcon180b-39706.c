//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100
#define POROSITY 0.5
#define VISIT 0
#define WALL 1
#define FLUID 2

int map[SIZE][SIZE];
int fluid_count = 0;

void init() {
    srand(time(NULL));
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            map[i][j] = VISIT;
        }
    }
}

void percolate() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (map[i][j] == VISIT) {
                int count = 0;
                int k;
                for (k = -1; k <= 1; k++) {
                    if (i + k >= 0 && i + k < SIZE && map[i + k][j] == FLUID) {
                        count++;
                    }
                }
                for (k = -1; k <= 1; k++) {
                    if (j + k >= 0 && j + k < SIZE && map[i][j + k] == FLUID) {
                        count++;
                    }
                }
                if (count == 0) {
                    map[i][j] = WALL;
                } else {
                    fluid_count++;
                    map[i][j] = FLUID;
                }
            }
        }
    }
}

void print_map() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (map[i][j] == WALL) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    init();
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (rand() % 100 < POROSITY * 100) {
                map[i][j] = FLUID;
            }
        }
    }
    percolate();
    print_map();
    printf("Fluid count: %d\n", fluid_count);
    return 0;
}