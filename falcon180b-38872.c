//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 100
#define WIDTH 100
#define DROPS 500

typedef struct {
    int x, y;
} Drop;

void init(Drop rain[]);
void draw(Drop rain[], int size);
void move(Drop rain[], int size);
void add(Drop rain[], int x, int y);

int main() {
    srand(time(NULL));

    Drop rain[DROPS];
    init(rain);

    while (1) {
        system("clear");
        draw(rain, DROPS);
        move(rain, DROPS);
        usleep(16666);
    }

    return 0;
}

void init(Drop rain[]) {
    int i;

    for (i = 0; i < DROPS; i++) {
        rain[i].x = rand() % WIDTH;
        rain[i].y = -HEIGHT;
    }
}

void draw(Drop rain[], int size) {
    int i;

    for (i = 0; i < size; i++) {
        if (rain[i].y >= 0 && rain[i].y < HEIGHT) {
            printf("*");
        } else {
            printf(" ");
        }
    }
}

void move(Drop rain[], int size) {
    int i;

    for (i = 0; i < size; i++) {
        rain[i].y++;

        if (rain[i].y >= HEIGHT) {
            rain[i].y = -HEIGHT;
            rain[i].x = rand() % WIDTH;
        }
    }
}

void add(Drop rain[], int x, int y) {
    int i;

    for (i = 0; i < DROPS; i++) {
        if (rain[i].x == x && rain[i].y == y) {
            return;
        }
    }

    rain[i].x = x;
    rain[i].y = y;
}