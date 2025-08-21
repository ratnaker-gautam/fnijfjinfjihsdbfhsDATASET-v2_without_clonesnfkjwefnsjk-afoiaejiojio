//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define DROPS 20

int weather[HEIGHT][WIDTH];
int drops[DROPS][2];
int dropCount = 0;
int dropSpeed = 2;

void init() {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            weather[i][j] = rand() % 2;
        }
    }
    for (int i = 0; i < DROPS; i++) {
        drops[i][0] = rand() % WIDTH;
        drops[i][1] = -1;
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
    for (int i = 0; i < dropCount; i++) {
        int x = drops[i][0];
        int y = drops[i][1];
        printf("*");
        if (y == HEIGHT - 1) {
            dropCount--;
            initDrop();
        } else {
            drops[i][1]++;
        }
    }
}

void initDrop() {
    drops[dropCount][0] = rand() % WIDTH;
    drops[dropCount][1] = -1;
    dropCount++;
}

int main() {
    init();
    while (1) {
        draw();
        usleep(100000);
    }
    return 0;
}