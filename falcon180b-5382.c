//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 80
#define HEIGHT 25
#define NUM_RAINDROPS 500
#define DROPS_PER_LINE (NUM_RAINDROPS / HEIGHT)
#define DROP_SPEED 1
#define DROP_SIZE 1

typedef struct {
    int x, y;
    int speed;
} Raindrop;

void init_raindrops(Raindrop* raindrops) {
    int i;
    for (i = 0; i < NUM_RAINDROPS; i++) {
        raindrops[i].x = rand() % WIDTH;
        raindrops[i].y = -DROP_SIZE;
        raindrops[i].speed = DROP_SPEED;
    }
}

void draw_raindrop(Raindrop* raindrop, int color) {
    int x = raindrop->x;
    int y = raindrop->y;
    if (y >= HEIGHT) {
        return;
    }
    int index = y * WIDTH + x;
    if (index >= 0 && index < WIDTH * HEIGHT) {
        printf("\x1B[48;5;%dm ", color);
        printf("\x1B[0m");
    }
}

void simulate_rain(Raindrop* raindrops) {
    int i;
    for (i = 0; i < NUM_RAINDROPS; i++) {
        raindrops[i].y += raindrops[i].speed;
        if (raindrops[i].y >= HEIGHT) {
            raindrops[i].y = -DROP_SIZE;
            raindrops[i].x = rand() % WIDTH;
        }
    }
}

int main() {
    srand(time(NULL));

    Raindrop raindrops[NUM_RAINDROPS];
    init_raindrops(raindrops);

    while (1) {
        system("clear");
        int i;
        for (i = 0; i < HEIGHT; i++) {
            int num_drops = DROPS_PER_LINE;
            if (i == HEIGHT - 1) {
                num_drops = NUM_RAINDROPS - (HEIGHT - 1) * DROPS_PER_LINE;
            }
            int j;
            for (j = 0; j < num_drops; j++) {
                Raindrop* drop = &raindrops[i * DROPS_PER_LINE + j];
                draw_raindrop(drop, 15);
            }
        }
        simulate_rain(raindrops);
        usleep(10000);
    }

    return 0;
}