//MISTRAL-7B DATASET v1.0 Category: GPS Navigation Simulation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#define PI M_PI

typedef struct {
    double x, y;
    double vx, vy;
    double theta;
} Vehicle;

void updatePosition(Vehicle *vehicle, double dt) {
    double dx = vehicle->vx * dt;
    double dy = vehicle->vy * dt;

    vehicle->x += dx * cos(vehicle->theta) - dy * sin(vehicle->theta);
    vehicle->y += dx * sin(vehicle->theta) + dy * cos(vehicle->theta);
}

void updateVelocity(Vehicle *vehicle, double dt) {
    vehicle->vx += dt * 10 * cos(vehicle->theta);
    vehicle->vy += dt * 10 * sin(vehicle->theta);
}

void updateHeading(Vehicle *vehicle, double dt) {
    double deltaTheta = dt * 5;
    vehicle->theta += deltaTheta;
}

void printPosition(Vehicle vehicle) {
    printf("Position: (%lf, %lf)\n", vehicle.x, vehicle.y);
    printf("Velocity: (%lf, %lf)\n", vehicle.vx, vehicle.vy);
    printf("Heading: %lf degrees\n", vehicle.theta * (180 / PI));
}

int main() {
    Vehicle vehicle = {0.0, 0.0, 0.0, 0.0, 0.0};

    for (int i = 0; i < 10; i++) {
        double dt = 0.1;

        updatePosition(&vehicle, dt);
        updateVelocity(&vehicle, dt);
        updateHeading(&vehicle, dt);

        printPosition(vehicle);
    }

    return 0;
}