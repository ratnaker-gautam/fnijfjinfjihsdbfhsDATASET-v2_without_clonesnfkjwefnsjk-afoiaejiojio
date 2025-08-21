//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 20
#define DROPS 100
#define PROBABILITY 0.5

int grid[SIZE][SIZE];
int drops = 0;

void init() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            grid[i][j] = 0;
        }
    }
}

void droplet() {
    int x, y, count;
    count = 0;
    srand(time(NULL));
    while (count < DROPS) {
        x = rand() % SIZE;
        y = rand() % SIZE;
        if (grid[x][y] == 0) {
            grid[x][y] = 1;
            count++;
        }
    }
    drops++;
}

void display() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (grid[i][j] == 1) {
                printf("*");
            }
            else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    int i, j, k;
    init();
    for (i = 0; i < DROPS; i++) {
        droplet();
    }
    display();
    printf("Total drops: %d\n", drops);
    return 0;
}