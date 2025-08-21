//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_LANES 3
#define MAX_DIST 1000
#define MIN_DIST 1
#define MAX_SPEED 50
#define MIN_SPEED 0
#define DT 0.1

typedef struct {
    int lane;
    double pos;
    double speed;
} Car;

typedef struct {
    int num_lanes;
    Car cars[MAX_LANES][MAX_DIST];
} Road;

void init_road(Road *road) {
    road->num_lanes = MAX_LANES;
    for (int i = 0; i < MAX_LANES; i++) {
        for (int j = 0; j < MAX_DIST; j++) {
            road->cars[i][j].lane = i;
            road->cars[i][j].pos = j;
            road->cars[i][j].speed = 0;
        }
    }
}

void print_road(Road *road) {
    for (int i = 0; i < MAX_LANES; i++) {
        for (int j = 0; j < MAX_DIST; j++) {
            if (road->cars[i][j].speed > 0) {
                printf("*");
            } else {
                printf("-");
            }
        }
        printf("\n");
    }
}

void update_road(Road *road) {
    for (int i = 0; i < MAX_LANES; i++) {
        for (int j = 0; j < MAX_DIST; j++) {
            Car *car = &road->cars[i][j];
            car->pos += car->speed * DT;
            if (car->pos > MAX_DIST) {
                car->pos = 0;
            }
            if (car->pos < 0) {
                car->pos = MAX_DIST;
            }
            if (car->pos < MIN_DIST) {
                car->speed = 0;
            } else {
                car->speed += 0.1;
                if (car->speed > MAX_SPEED) {
                    car->speed = MAX_SPEED;
                }
            }
        }
    }
}

int main() {
    Road road;
    init_road(&road);

    for (int t = 0; t < 100; t++) {
        update_road(&road);
        print_road(&road);
    }

    return 0;
}