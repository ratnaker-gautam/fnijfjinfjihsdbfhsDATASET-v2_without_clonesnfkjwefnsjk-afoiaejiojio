//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 80
#define HEIGHT 24
#define NUM_RAINDROPS 1000

typedef struct {
    int x, y;
    int dx, dy;
    int age;
} Raindrop;

Raindrop raindrops[NUM_RAINDROPS];

void init_raindrops() {
    int i;
    for (i = 0; i < NUM_RAINDROPS; i++) {
        raindrops[i].x = rand() % WIDTH;
        raindrops[i].y = -raindrops[i].x / 2;
        raindrops[i].dx = (rand() % 3) - 1;
        raindrops[i].dy = (rand() % 3) - 1;
        raindrops[i].age = 0;
    }
}

void draw_raindrop(Raindrop r) {
    int x = r.x + r.age * r.dx;
    int y = r.y + r.age * r.dy;
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        printf("*");
    }
}

void simulate_weather(int duration) {
    int i;
    srand(time(NULL));
    init_raindrops();

    for (i = 0; i < duration; i++) {
        clear_screen();
        for (int j = 0; j < NUM_RAINDROPS; j++) {
            draw_raindrop(raindrops[j]);
        }
        usleep(100000); // 100ms

        for (int j = 0; j < NUM_RAINDROPS; j++) {
            raindrops[j].age++;
            if (raindrops[j].age > 30) {
                init_raindrops();
            }
        }
    }
}

void clear_screen() {
    for (int i = 0; i < HEIGHT; i++) {
        printf("\n");
    }
}

int main() {
    int duration;

    printf("How long do you want to simulate the weather? ");
    scanf("%d", &duration);

    simulate_weather(duration);

    return 0;
}