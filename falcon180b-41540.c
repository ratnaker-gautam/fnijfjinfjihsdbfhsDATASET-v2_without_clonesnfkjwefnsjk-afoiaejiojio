//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define TIME_LIMIT 10
#define TIME_STEP 1
#define MIN_DELTA 1e-6

typedef struct {
    double t;
    double x;
    double v;
} object;

void update(object *obj) {
    obj->v += 0.1;
    obj->x += obj->v * TIME_STEP;
    if (obj->x > TIME_LIMIT) {
        obj->x = TIME_LIMIT;
        obj->v = 0;
    }
}

void time_travel(object *obj, int steps) {
    double t = obj->t;
    double dt = (double)steps / (double)TIME_STEP;
    double dx = obj->x + obj->v * dt;
    double dv = obj->v - 0.1 * dt;
    double new_t = t + dt;
    obj->t = new_t;
    obj->x = dx;
    obj->v = dv;
}

int main() {
    srand(time(NULL));
    object obj = {0, 0, 0};
    for (int i = 0; i < TIME_LIMIT; i++) {
        double t = i / (double)TIME_LIMIT;
        double x = (double)rand() / (double)RAND_MAX * t;
        double v = (double)rand() / (double)RAND_MAX * 2 - 1;
        obj.t = t;
        obj.x = x;
        obj.v = v;
        update(&obj);
    }
    printf("Initial state:\n");
    printf("t = %f\n", obj.t);
    printf("x = %f\n", obj.x);
    printf("v = %f\n", obj.v);
    int steps = (int)round(1 / MIN_DELTA);
    for (int i = 0; i < steps; i++) {
        time_travel(&obj, steps);
    }
    printf("Final state:\n");
    printf("t = %f\n", obj.t);
    printf("x = %f\n", obj.x);
    printf("v = %f\n", obj.v);
    return 0;
}