//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 50
#define DROPS 50

typedef struct {
    int x;
    int y;
} Drop;

void init(Drop rain[DROPS]) {
    srand(time(NULL));
    for (int i = 0; i < DROPS; ++i) {
        rain[i].x = rand() % WIDTH;
        rain[i].y = -1;
    }
}

void draw(Drop rain[DROPS]) {
    system("clear");
    for (int i = 0; i < DROPS; ++i) {
        if (rain[i].y >= 0) {
            printf("*");
        } else {
            printf(" ");
        }
    }
    printf("\n");
}

void move(Drop rain[DROPS]) {
    for (int i = 0; i < DROPS; ++i) {
        if (rain[i].y < HEIGHT - 1) {
            ++rain[i].y;
        } else {
            rain[i].y = -1;
            rain[i].x = rand() % WIDTH;
        }
    }
}

int main() {
    Drop rain[DROPS];
    init(rain);

    while (1) {
        draw(rain);
        move(rain);
        usleep(100000);
    }

    return 0;
}