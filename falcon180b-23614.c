//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24

// Define our vehicle
typedef struct {
    int x, y;
    int speed;
    int direction;
} Vehicle;

// Initialize our vehicle
void init_vehicle(Vehicle *v) {
    v->x = 0;
    v->y = 0;
    v->speed = 0;
    v->direction = 1;
}

// Move our vehicle
void move_vehicle(Vehicle *v) {
    v->x += v->speed * v->direction;
    if (v->x >= WIDTH || v->x <= 0) {
        v->direction *= -1;
        v->speed *= 0.9;
    }
}

// Draw our vehicle
void draw_vehicle(Vehicle v) {
    printf("\x1b[H\x1b[2J");
    for (int i = 0; i < v.y; i++) {
        printf("\n");
    }
    printf("\x1b[%d;%dH", v.x, v.y);
    printf("O");
}

// Our main game loop
int main() {
    srand(time(NULL));

    Vehicle v;
    init_vehicle(&v);

    while (1) {
        system("clear");
        draw_vehicle(v);
        move_vehicle(&v);
        usleep(100000);
    }

    return 0;
}