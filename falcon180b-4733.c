//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point position;
    Point velocity;
    Point acceleration;
    int max_speed;
    int max_acceleration;
    int max_turn;
} Vehicle;

Vehicle create_vehicle(int x, int y, int max_speed, int max_acceleration, int max_turn) {
    Vehicle v = {
       .position = {x, y},
       .velocity = {0, 0},
       .acceleration = {0, 0},
       .max_speed = max_speed,
       .max_acceleration = max_acceleration,
       .max_turn = max_turn
    };
    return v;
}

void update_vehicle(Vehicle *v, int dt) {
    Point a = {0, 0};
    if (v->acceleration.x > 0) {
        a.x = v->max_acceleration;
    } else if (v->acceleration.x < 0) {
        a.x = -v->max_acceleration;
    }
    if (v->acceleration.y > 0) {
        a.y = v->max_acceleration;
    } else if (v->acceleration.y < 0) {
        a.y = -v->max_acceleration;
    }
    v->velocity.x += v->acceleration.x * dt;
    v->velocity.y += v->acceleration.y * dt;
    v->position.x += v->velocity.x * dt;
    v->position.y += v->velocity.y * dt;
}

void turn_vehicle(Vehicle *v, int dt, int turn) {
    float angle = turn * PI / 180.0;
    v->acceleration.x = cos(angle) * v->max_turn;
    v->acceleration.y = sin(angle) * v->max_turn;
}

void draw_vehicle(Vehicle v) {
    printf("Vehicle: (%d, %d) Velocity: (%d, %d) Acceleration: (%d, %d)\n",
           v.position.x, v.position.y, v.velocity.x, v.velocity.y, v.acceleration.x, v.acceleration.y);
}

int main() {
    Vehicle v = create_vehicle(0, 0, 100, 20, 45);
    int dt = 10;
    int turn = 90;
    for (int i = 0; i < 10; i++) {
        update_vehicle(&v, dt);
        turn_vehicle(&v, dt, turn);
        draw_vehicle(v);
    }
    return 0;
}