//Code Llama-13B DATASET v1.0 Category: Traffic Flow Simulation ; Style: future-proof
/*
 * Traffic Flow Simulation
 * Future-proof example program
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_CARS 100
#define MAX_LANES 4

struct car {
    int id;
    double speed;
    double position;
    int lane;
};

struct road {
    int num_cars;
    struct car cars[MAX_CARS];
    int num_lanes;
    double length;
    double speed_limit;
};

void init_road(struct road *r) {
    r->num_cars = 0;
    r->num_lanes = MAX_LANES;
    r->length = 100.0;
    r->speed_limit = 50.0;
}

void add_car(struct road *r, int id, double speed, double position, int lane) {
    r->cars[r->num_cars].id = id;
    r->cars[r->num_cars].speed = speed;
    r->cars[r->num_cars].position = position;
    r->cars[r->num_cars].lane = lane;
    r->num_cars++;
}

void simulate_traffic(struct road *r, double time) {
    for (int i = 0; i < r->num_cars; i++) {
        r->cars[i].position += r->cars[i].speed * time;
        if (r->cars[i].position > r->length) {
            r->cars[i].position = 0.0;
        }
    }
}

int main() {
    struct road r;
    init_road(&r);
    add_car(&r, 1, 50.0, 0.0, 1);
    add_car(&r, 2, 30.0, 10.0, 2);
    add_car(&r, 3, 20.0, 20.0, 3);
    simulate_traffic(&r, 1.0);
    printf("Car 1: %f\n", r.cars[0].position);
    printf("Car 2: %f\n", r.cars[1].position);
    printf("Car 3: %f\n", r.cars[2].position);
    return 0;
}