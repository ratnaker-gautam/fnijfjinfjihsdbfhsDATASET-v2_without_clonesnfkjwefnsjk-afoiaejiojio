//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define W 80
#define H 40
#define D 4
#define T 20
#define P 10

#define C(x, y) (3*(y)*W + (x))

int weather[H][W];

void init_weather() {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < H; ++i) {
        for (j = 0; j < W; ++j) {
            weather[i][j] = rand() % 256;
        }
    }
}

void draw_weather() {
    int i, j;
    for (i = 0; i < H; ++i) {
        for (j = 0; j < W; ++j) {
            printf("%d ", weather[i][j]);
        }
        printf("\n");
    }
}

void evolve_weather() {
    int i, j, k, l;
    for (i = 0; i < H; ++i) {
        for (j = 0; j < W; ++j) {
            int sum = 0;
            for (k = -D; k <= D; ++k) {
                for (l = -D; l <= D; ++l) {
                    sum += weather[(i+k+H)%H][(j+l+W)%W];
                }
            }
            weather[i][j] += (sum - weather[i][j]) / T;
        }
    }
}

int main() {
    init_weather();
    int t = 0;
    while (1) {
        system("clear");
        draw_weather();
        printf("\033[H\033[2J");
        evolve_weather();
        printf("\033[H\033[2J");
        t = (t + 1) % P;
        if (t == 0) {
            init_weather();
        }
        usleep(100000);
    }
    return 0;
}