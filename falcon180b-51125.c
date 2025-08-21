//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 20
#define NUM_RAINDROPS 100

typedef struct {
    int x;
    int y;
} Raindrop;

void init(Raindrop rain[]);
void draw(Raindrop rain[]);
void move(Raindrop rain[]);
void add_raindrop(Raindrop rain[]);

int main() {
    srand(time(NULL));

    Raindrop rain[NUM_RAINDROPS];
    init(rain);

    while (1) {
        system("clear");
        draw(rain);
        move(rain);

        usleep(100000);
    }

    return 0;
}

void init(Raindrop rain[]) {
    for (int i = 0; i < NUM_RAINDROPS; i++) {
        rain[i].x = rand() % WIDTH;
        rain[i].y = -10;
    }
}

void draw(Raindrop rain[]) {
    for (int i = 0; i < NUM_RAINDROPS; i++) {
        printf("*");
    }
    printf("\n");
}

void move(Raindrop rain[]) {
    for (int i = 0; i < NUM_RAINDROPS; i++) {
        rain[i].y += 1;

        if (rain[i].y >= HEIGHT) {
            rain[i].y = -10;
        }
    }
}

void add_raindrop(Raindrop rain[]) {
    for (int i = 0; i < NUM_RAINDROPS; i++) {
        if (rain[i].y == -10) {
            rain[i].x = rand() % WIDTH;
            rain[i].y = 0;
        }
    }
}