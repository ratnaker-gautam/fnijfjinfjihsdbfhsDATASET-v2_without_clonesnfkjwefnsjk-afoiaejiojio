//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

typedef struct {
    double x, y, z;
} Vector;

typedef struct {
    Vector position;
    Vector velocity;
    Vector acceleration;
} Vehicle;

void initialize_vehicle(Vehicle* vehicle) {
    vehicle->position.x = 0;
    vehicle->position.y = 0;
    vehicle->position.z = 0;
    vehicle->velocity.x = 0;
    vehicle->velocity.y = 0;
    vehicle->velocity.z = 0;
    vehicle->acceleration.x = 0;
    vehicle->acceleration.y = 0;
    vehicle->acceleration.z = 0;
}

void update_vehicle_position(Vehicle* vehicle, double dt) {
    vehicle->position.x += vehicle->velocity.x * dt;
    vehicle->position.y += vehicle->velocity.y * dt;
    vehicle->position.z += vehicle->velocity.z * dt;
}

void update_vehicle_velocity(Vehicle* vehicle, double dt) {
    vehicle->velocity.x += vehicle->acceleration.x * dt;
    vehicle->velocity.y += vehicle->acceleration.y * dt;
    vehicle->velocity.z += vehicle->acceleration.z * dt;
}

void update_vehicle_acceleration(Vehicle* vehicle, double dt) {
    vehicle->acceleration.x = 0;
    vehicle->acceleration.y = 0;
    vehicle->acceleration.z = 0;
}

void simulate_vehicle(Vehicle* vehicle, double dt) {
    update_vehicle_acceleration(vehicle, dt);
    update_vehicle_velocity(vehicle, dt);
    update_vehicle_position(vehicle, dt);
}

int main() {
    srand(time(NULL));
    Vehicle vehicle;
    initialize_vehicle(&vehicle);
    for (int i = 0; i < 1000; i++) {
        double dt = 0.01;
        int direction = rand() % 2 == 0? 1 : -1;
        vehicle.acceleration.x = direction * dt * 100;
        simulate_vehicle(&vehicle, dt);
        printf("Vehicle position: (%f, %f, %f)\n", vehicle.position.x, vehicle.position.y, vehicle.position.z);
    }
    return 0;
}