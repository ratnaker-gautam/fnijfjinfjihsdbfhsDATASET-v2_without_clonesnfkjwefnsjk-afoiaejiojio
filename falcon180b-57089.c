//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define DROPS 200
#define DROPSIZE 1

int weather[HEIGHT][WIDTH];

void init() {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            weather[i][j] = rand() % 2;
        }
    }
}

void draw() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (weather[i][j] == 0) {
                printf(" ");
            } else {
                printf("*");
            }
        }
        printf("\n");
    }
}

void raindrop(int x, int y) {
    while (y < HEIGHT - DROPSIZE) {
        weather[y][x] = 1;
        y++;
    }
}

int main() {
    init();
    int x, y;
    while (1) {
        draw();
        for (int i = 0; i < DROPS; i++) {
            x = rand() % WIDTH;
            y = 0;
            raindrop(x, y);
        }
        usleep(100000);
        system("clear");
    }
    return 0;
}