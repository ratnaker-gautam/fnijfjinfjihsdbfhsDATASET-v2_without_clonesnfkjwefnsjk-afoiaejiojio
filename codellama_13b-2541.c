//Code Llama-13B DATASET v1.0 Category: Traffic Flow Simulation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARS 10
#define NUM_LANES 4
#define TIME_STEP 0.1

struct car {
    double x, y, v, a;
};

struct road {
    int num_cars;
    struct car cars[NUM_CARS];
};

void update_cars(struct road *r) {
    for (int i = 0; i < r->num_cars; i++) {
        struct car *c = &r->cars[i];
        c->x += c->v * TIME_STEP;
        c->v += c->a * TIME_STEP;
    }
}

void print_road(struct road *r) {
    for (int i = 0; i < r->num_cars; i++) {
        struct car *c = &r->cars[i];
        printf("Car %d: x=%f, v=%f\n", i, c->x, c->v);
    }
}

int main() {
    struct road r;
    r.num_cars = NUM_CARS;
    for (int i = 0; i < r.num_cars; i++) {
        struct car *c = &r.cars[i];
        c->x = i * 10.0;
        c->v = 50.0;
        c->a = 0.0;
    }

    for (int i = 0; i < 100; i++) {
        update_cars(&r);
        print_road(&r);
        printf("\n");
    }

    return 0;
}