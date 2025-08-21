//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24
#define SPEED 5
#define DELAY 100000

typedef struct {
    char shape;
    int x, y;
    int dx, dy;
} vehicle;

void draw_vehicle(vehicle *v) {
    int i, j;

    for (i = 0; i < v->y; i++) {
        for (j = 0; j < v->x; j++) {
            if ((i >= v->y - 1 && i <= v->y + 1) && (j >= v->x - 1 && j <= v->x + 1)) {
                printf("X");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void move_vehicle(vehicle *v) {
    v->x += v->dx;
    v->y += v->dy;

    if (v->x >= WIDTH - v->x) {
        v->dx = -SPEED;
    } else if (v->x <= 0) {
        v->dx = SPEED;
    }

    if (v->y >= HEIGHT - v->y) {
        v->dy = -SPEED;
    } else if (v->y <= 0) {
        v->dy = SPEED;
    }
}

void simulate_vehicle(vehicle *v, int duration) {
    int i;

    for (i = 0; i < duration; i++) {
        move_vehicle(v);
        usleep(DELAY);
        draw_vehicle(v);
        printf("\033[H");
    }
}

int main() {
    vehicle v = { 'X', 0, 0, SPEED, SPEED };

    srand(time(NULL));

    simulate_vehicle(&v, rand() % 1000 + 1000);

    return 0;
}