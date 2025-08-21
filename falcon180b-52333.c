//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159265358979323846
#define MAX_SPEED 100
#define MIN_SPEED 0
#define MAX_TURN_RATE 100
#define MIN_TURN_RATE -100

// Define the remote control vehicle struct
typedef struct {
    double x;
    double y;
    double speed;
    double turn_rate;
} Vehicle;

// Initialize the remote control vehicle
Vehicle init_vehicle() {
    Vehicle v;
    v.x = 0;
    v.y = 0;
    v.speed = 0;
    v.turn_rate = 0;
    return v;
}

// Move the remote control vehicle
void move_vehicle(Vehicle* v, int speed, int turn_rate) {
    double dt = 0.1;
    double dx = v->speed * cos(v->turn_rate) * dt;
    double dy = v->speed * sin(v->turn_rate) * dt;
    v->x += dx;
    v->y += dy;
    v->speed += speed * dt;
    if (v->speed > MAX_SPEED) {
        v->speed = MAX_SPEED;
    } else if (v->speed < MIN_SPEED) {
        v->speed = MIN_SPEED;
    }
    v->turn_rate += turn_rate * dt;
    if (v->turn_rate > MAX_TURN_RATE) {
        v->turn_rate = MAX_TURN_RATE;
    } else if (v->turn_rate < MIN_TURN_RATE) {
        v->turn_rate = MIN_TURN_RATE;
    }
}

// Draw the remote control vehicle
void draw_vehicle(Vehicle v) {
    printf("%.2f, %.2f\n", v.x, v.y);
}

// Main function
int main() {
    srand(time(NULL));
    Vehicle v = init_vehicle();
    int speed = rand() % 101 - 50;
    int turn_rate = rand() % 201 - 100;
    move_vehicle(&v, speed, turn_rate);
    draw_vehicle(v);
    return 0;
}