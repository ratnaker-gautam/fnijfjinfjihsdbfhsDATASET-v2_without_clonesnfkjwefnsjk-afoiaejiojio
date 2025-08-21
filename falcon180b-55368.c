//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159265358979323846

// Vehicle structure
typedef struct {
    double x, y, vx, vy;
    double theta, omega;
} Vehicle;

// Function prototypes
void init(Vehicle *v);
void move(Vehicle *v, double dt);
void turn(Vehicle *v, double dt, double angle);
void draw(Vehicle *v);

// Main function
int main() {
    srand(time(NULL));

    // Initialize vehicle
    Vehicle v;
    init(&v);

    // Main loop
    while (1) {
        move(&v, 0.1);
        turn(&v, 0.1, 0.5);
        draw(&v);
    }

    return 0;
}

// Initialize vehicle
void init(Vehicle *v) {
    v->x = rand() % 500;
    v->y = rand() % 500;
    v->vx = 0;
    v->vy = 0;
    v->theta = rand() % 360;
    v->omega = 0;
}

// Move vehicle
void move(Vehicle *v, double dt) {
    double dx = cos(v->theta) * v->vx * dt;
    double dy = sin(v->theta) * v->vy * dt;

    v->x += dx;
    v->y += dy;
}

// Turn vehicle
void turn(Vehicle *v, double dt, double angle) {
    v->omega = angle * dt;
}

// Draw vehicle
void draw(Vehicle *v) {
    printf("Vehicle: (%lf, %lf) %lf\n", v->x, v->y, v->theta);
}