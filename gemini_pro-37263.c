//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_VEHICLES 100
#define MAX_SPEED 100
#define MIN_SPEED 0
#define MAX_ACCELERATION 10
#define MIN_ACCELERATION -10
#define MAX_DECELERATION -10
#define MIN_DECELERATION -100

typedef struct vehicle {
    double x;
    double y;
    double v;
    double a;
} vehicle;

vehicle vehicles[MAX_VEHICLES];

void init_traffic() {
    for (int i = 0; i < MAX_VEHICLES; i++) {
        vehicles[i].x = rand() % 1000;
        vehicles[i].y = rand() % 1000;
        vehicles[i].v = rand() % MAX_SPEED;
        vehicles[i].a = rand() % MAX_ACCELERATION;
    }
}

void update_traffic() {
    for (int i = 0; i < MAX_VEHICLES; i++) {
        vehicles[i].x += vehicles[i].v * cos(vehicles[i].a);
        vehicles[i].y += vehicles[i].v * sin(vehicles[i].a);
        vehicles[i].v += vehicles[i].a;
        vehicles[i].a = rand() % MAX_ACCELERATION;
    }
}

void draw_traffic() {
    for (int i = 0; i < MAX_VEHICLES; i++) {
        printf("Vehicle %d: (%f, %f, %f, %f)\n", i, vehicles[i].x, vehicles[i].y, vehicles[i].v, vehicles[i].a);
    }
}

int main() {
    init_traffic();
    update_traffic();
    draw_traffic();
    return 0;
}