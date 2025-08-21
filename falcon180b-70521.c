//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 100
#define WIDTH 100
#define DROPS 5000

int weather[HEIGHT][WIDTH];

void init() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            weather[i][j] = 0;
        }
    }
}

void rain(int x, int y) {
    int i, j;
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 5; j++) {
            weather[y + i][x + j] = 1;
        }
    }
}

void simulate() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (weather[i][j] == 1) {
                weather[i][j] = 0;
            } else if (weather[i][j] == 0 && rand() % 100 < 50) {
                rain(i, j);
            }
        }
    }
}

void print() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (weather[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(0));
    init();
    while (1) {
        simulate();
        print();
        usleep(100000);
    }
    return 0;
}