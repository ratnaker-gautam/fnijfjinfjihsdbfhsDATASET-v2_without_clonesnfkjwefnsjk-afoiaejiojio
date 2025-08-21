//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265359
#define G 9.81

typedef struct {
    double x;
    double y;
    double z;
} Vector3D;

typedef struct {
    Vector3D position;
    Vector3D velocity;
    Vector3D acceleration;
    double mass;
    double radius;
} Drone;

Drone createDrone() {
    Drone drone;
    drone.mass = 1.0;
    drone.radius = 0.1;
    drone.position.x = 0.0;
    drone.position.y = 0.0;
    drone.position.z = 0.0;
    drone.velocity.x = 0.0;
    drone.velocity.y = 0.0;
    drone.velocity.z = 0.0;
    drone.acceleration.x = 0.0;
    drone.acceleration.y = 0.0;
    drone.acceleration.z = 0.0;
    return drone;
}

void updateDrone(Drone* drone, double dt) {
    Vector3D force;
    force.x = 0.0;
    force.y = 0.0;
    force.z = -drone->mass * G;
    drone->acceleration.x = force.x / drone->mass;
    drone->acceleration.y = force.y / drone->mass;
    drone->acceleration.z = force.z / drone->mass;
    drone->velocity.x += drone->acceleration.x * dt;
    drone->velocity.y += drone->acceleration.y * dt;
    drone->velocity.z += drone->acceleration.z * dt;
    drone->position.x += drone->velocity.x * dt;
    drone->position.y += drone->velocity.y * dt;
    drone->position.z += drone->velocity.z * dt;
}

void printDronePosition(Drone drone) {
    printf("Position: (%lf, %lf, %lf)\n", drone.position.x, drone.position.y, drone.position.z);
    printf("Velocity: (%lf, %lf, %lf)\n", drone.velocity.x, drone.velocity.y, drone.velocity.z);
    printf("Acceleration: (%lf, %lf, %lf)\n", drone.acceleration.x, drone.acceleration.y, drone.acceleration.z);
}

int main() {
    srand(time(NULL));
    Drone drone = createDrone();
    double dt = 0.01;
    int numSteps = 100;
    for (int i = 0; i < numSteps; i++) {
        updateDrone(&drone, dt);
        printDronePosition(drone);
    }
    return 0;
}