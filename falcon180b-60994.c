//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SPEED 100
#define MAX_TURN 100
#define MAX_ACCELERATION 10
#define MAX_DECELERATION 10

typedef struct {
    int speed;
    int turn;
    int acceleration;
    int deceleration;
} Vehicle;

void init_vehicle(Vehicle *v) {
    v->speed = 0;
    v->turn = 0;
    v->acceleration = 0;
    v->deceleration = 0;
}

void set_speed(Vehicle *v, int speed) {
    v->speed = speed;
}

void set_turn(Vehicle *v, int turn) {
    v->turn = turn;
}

void set_acceleration(Vehicle *v, int acceleration) {
    v->acceleration = acceleration;
}

void set_deceleration(Vehicle *v, int deceleration) {
    v->deceleration = deceleration;
}

void move_vehicle(Vehicle *v, int dt) {
    v->speed += v->acceleration * dt;
    v->speed = (v->speed > MAX_SPEED)? MAX_SPEED : v->speed;
    v->speed = (v->speed < 0)? 0 : v->speed;

    v->turn += v->deceleration * dt;
    v->turn = (v->turn > MAX_TURN)? MAX_TURN : v->turn;
    v->turn = (v->turn < 0)? 0 : v->turn;
}

void remote_control(Vehicle *v, int dt, int speed, int turn) {
    v->acceleration = (speed - v->speed) / dt;
    v->deceleration = (turn - v->turn) / dt;

    move_vehicle(v, dt);
}

int main(void) {
    srand(time(NULL));

    Vehicle v;
    init_vehicle(&v);

    int max_time = 10000;
    int time = 0;

    while (time < max_time) {
        int speed = rand() % MAX_SPEED;
        int turn = rand() % MAX_TURN;

        remote_control(&v, 10, speed, turn);

        printf("Vehicle speed: %d, turn: %d\n", v.speed, v.turn);

        time += 10;
    }

    return 0;
}