//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define NUM_PLANETS 8
#define WIDTH 80
#define HEIGHT 25

typedef struct {
    double x;
    double y;
    double vx;
    double vy;
    char symbol;
} Planet;

Planet planets[NUM_PLANETS] = {
    {0.0, 0.0, 0.0, 0.0, 'S'},
    {10.0, 0.0, 0.0, 2.0, 'M'},
    {20.0, 0.0, 0.0, 1.5, 'V'},
    {30.0, 0.0, 0.0, 1.0, 'E'},
    {40.0, 0.0, 0.0, 0.5, 'M'},
    {50.0, 0.0, 0.0, 0.25, 'J'},
    {60.0, 0.0, 0.0, 0.125, 'S'},
    {70.0, 0.0, 0.0, 0.0625, 'N'}
};

void update_positions() {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].x += planets[i].vx;
        planets[i].y += planets[i].vy;
    }
}

void draw_screen() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            char c = ' ';
            for (int k = 0; k < NUM_PLANETS; k++) {
                if (planets[k].x == j && planets[k].y == i) {
                    c = planets[k].symbol;
                }
            }
            printf("%c", c);
        }
        printf("\n");
    }
}

int main() {
    while (1) {
        update_positions();
        draw_screen();
        usleep(100000);
    }
    return 0;
}