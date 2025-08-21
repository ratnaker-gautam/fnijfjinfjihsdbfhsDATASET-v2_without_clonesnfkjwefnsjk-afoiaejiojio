//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SPEED 100
#define MAX_TURN_RATE 100
#define MIN_TURN_RATE -100
#define MAX_ACCELERATION 10
#define MIN_ACCELERATION -10
#define MAX_DECELERATION 10
#define MIN_DECELERATION -10

struct vehicle {
    float x;
    float y;
    float speed;
    float turn_rate;
};

void update_vehicle(struct vehicle* v, float acc, float dec, float turn) {
    float dx = v->speed * cos(v->turn_rate);
    float dy = v->speed * sin(v->turn_rate);
    v->x += dx;
    v->y += dy;
    v->speed += acc - dec;
    v->turn_rate += turn;
    if (v->speed < 0) {
        v->speed = 0;
    }
    if (v->turn_rate < MIN_TURN_RATE) {
        v->turn_rate = MIN_TURN_RATE;
    } else if (v->turn_rate > MAX_TURN_RATE) {
        v->turn_rate = MAX_TURN_RATE;
    }
}

void draw_vehicle(struct vehicle* v) {
    printf("Vehicle: (%f, %f)\n", v->x, v->y);
}

int main() {
    srand(time(NULL));
    struct vehicle v = {0, 0, 0, 0};
    float acceleration = rand() % (MAX_ACCELERATION - MIN_ACCELERATION + 1) + MIN_ACCELERATION;
    float deceleration = rand() % (MAX_DECELERATION - MIN_DECELERATION + 1) + MIN_DECELERATION;
    float turn_rate = rand() % (MAX_TURN_RATE - MIN_TURN_RATE + 1) + MIN_TURN_RATE;
    int i;
    for (i = 0; i < 1000; i++) {
        update_vehicle(&v, acceleration, deceleration, turn_rate);
        draw_vehicle(&v);
    }
    return 0;
}