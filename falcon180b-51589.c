//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double x;
    double y;
    double theta;
    double v;
    double w;
} Vehicle;

void move(Vehicle *vehicle, double dt) {
    double v_cos = vehicle->v * cos(vehicle->theta);
    double v_sin = vehicle->v * sin(vehicle->theta);
    vehicle->x += v_cos * dt;
    vehicle->y += v_sin * dt;
}

void turn(Vehicle *vehicle, double dt, double delta_theta) {
    vehicle->theta += delta_theta * dt;
    vehicle->v = sqrt(vehicle->v * vehicle->v + vehicle->w * vehicle->w);
    vehicle->w = 0;
}

int main() {
    int i, j;
    double dt = 0.1;
    double t = 0;
    double delta_theta = 0;
    Vehicle vehicle;
    vehicle.x = 0;
    vehicle.y = 0;
    vehicle.theta = 0;
    vehicle.v = 0;
    vehicle.w = 0;

    srand(time(NULL));
    for (i = 0; i < 1000; i++) {
        if (rand() % 2 == 0) {
            turn(&vehicle, dt, 0.1);
        } else {
            turn(&vehicle, dt, -0.1);
        }
        move(&vehicle, dt);
        printf("%f %f %f %f\n", vehicle.x, vehicle.y, vehicle.theta, vehicle.v);
        t += dt;
    }

    return 0;
}