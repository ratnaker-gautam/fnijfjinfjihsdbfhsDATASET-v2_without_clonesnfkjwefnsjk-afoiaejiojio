//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SPEED 100
#define MIN_SPEED 0
#define MAX_TURN_RATE 100
#define MIN_TURN_RATE -100
#define MAX_ACCELERATION 10
#define MIN_ACCELERATION -10
#define MAX_DISTANCE 1000
#define MIN_DISTANCE 1
#define MAX_TIME 100
#define MIN_TIME 1

struct vehicle {
    int speed;
    int turn_rate;
    int acceleration;
    int distance;
    int time;
};

void set_vehicle_speed(struct vehicle *v, int speed) {
    v->speed = speed;
}

void set_vehicle_turn_rate(struct vehicle *v, int turn_rate) {
    v->turn_rate = turn_rate;
}

void set_vehicle_acceleration(struct vehicle *v, int acceleration) {
    v->acceleration = acceleration;
}

void set_vehicle_distance(struct vehicle *v, int distance) {
    v->distance = distance;
}

void set_vehicle_time(struct vehicle *v, int time) {
    v->time = time;
}

void display_vehicle(struct vehicle *v) {
    printf("Speed: %d\n", v->speed);
    printf("Turn rate: %d\n", v->turn_rate);
    printf("Acceleration: %d\n", v->acceleration);
    printf("Distance: %d\n", v->distance);
    printf("Time: %d\n", v->time);
}

int main() {
    struct vehicle v;
    v.speed = 0;
    v.turn_rate = 0;
    v.acceleration = 0;
    v.distance = 0;
    v.time = 0;

    set_vehicle_speed(&v, 50);
    set_vehicle_turn_rate(&v, 20);
    set_vehicle_acceleration(&v, 5);
    set_vehicle_distance(&v, 500);
    set_vehicle_time(&v, 60);

    display_vehicle(&v);

    return 0;
}