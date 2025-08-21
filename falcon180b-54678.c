//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 80
#define HEIGHT 20
#define NUM_RAINDROPS 50

typedef struct {
    int x;
    int y;
    int speed;
} Raindrop;

void init_raindrops(Raindrop *raindrops) {
    for (int i = 0; i < NUM_RAINDROPS; i++) {
        raindrops[i].x = rand() % WIDTH;
        raindrops[i].y = -10;
        raindrops[i].speed = rand() % 10 + 1;
    }
}

void draw_raindrop(Raindrop *raindrop) {
    int x = raindrop->x;
    int y = raindrop->y;
    int speed = raindrop->speed;

    for (int i = 0; i < speed; i++) {
        printf("*");
        usleep(100000);
        y++;
    }
}

void simulate_rain(Raindrop *raindrops) {
    for (int i = 0; i < NUM_RAINDROPS; i++) {
        draw_raindrop(&raindrops[i]);
        usleep(100000);
    }
}

int main() {
    srand(time(NULL));

    Raindrop raindrops[NUM_RAINDROPS];
    init_raindrops(raindrops);

    printf("Press any key to start the rain simulation.\n");
    getchar();

    simulate_rain(raindrops);

    return 0;
}