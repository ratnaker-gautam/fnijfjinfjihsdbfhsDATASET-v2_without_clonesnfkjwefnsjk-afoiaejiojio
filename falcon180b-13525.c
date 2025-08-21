//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 50
#define HEIGHT 30
#define SPEED 5
#define RADIUS 5
#define DELAY 100

typedef struct {
    int x;
    int y;
    int dir;
    int speed;
    int radius;
} vehicle;

void draw(vehicle v) {
    int x = v.x - v.radius;
    int y = v.y - v.radius;

    for (int i = 0; i < v.radius * 2; i++) {
        for (int j = 0; j < v.radius * 2; j++) {
            if (i >= v.radius && j >= v.radius) {
                printf(" ");
            } else {
                printf("#");
            }
        }
        printf("\n");
    }
}

void move(vehicle *v) {
    v->x += v->speed * cos(v->dir);
    v->y += v->speed * sin(v->dir);
}

int main() {
    srand(time(NULL));

    vehicle v;
    v.x = rand() % WIDTH + 1;
    v.y = rand() % HEIGHT + 1;
    v.dir = rand() % 360;
    v.speed = SPEED;
    v.radius = RADIUS;

    while (1) {
        draw(v);
        move(&v);

        if (v.x < 0 || v.x >= WIDTH || v.y < 0 || v.y >= HEIGHT) {
            v.dir = rand() % 360;
            v.x = rand() % WIDTH + 1;
            v.y = rand() % HEIGHT + 1;
        }

        usleep(DELAY * 1000);
    }

    return 0;
}