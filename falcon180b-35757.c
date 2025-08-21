//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double x;
    double y;
    double z;
} Vector3D;

typedef struct {
    Vector3D position;
    Vector3D velocity;
    double altitude;
    double heading;
    double pitch;
    double roll;
    double throttle;
} DroneState;

void update_drone_state(DroneState* drone_state, double dt) {
    Vector3D acceleration = {0, 0, -9.81};
    Vector3D force = {0, 0, 0};
    Vector3D velocity_change = {0, 0, 0};

    double pitch_angle = drone_state->pitch * PI / 180;
    double roll_angle = drone_state->roll * PI / 180;

    force.x = cos(pitch_angle) * cos(roll_angle) * drone_state->throttle;
    force.y = sin(pitch_angle) * cos(roll_angle) * drone_state->throttle;
    force.z = sin(pitch_angle) * sin(roll_angle) * drone_state->throttle;

    velocity_change.x = force.x * dt;
    velocity_change.y = force.y * dt;
    velocity_change.z = force.z * dt;

    drone_state->velocity.x += velocity_change.x;
    drone_state->velocity.y += velocity_change.y;
    drone_state->velocity.z += velocity_change.z;

    drone_state->position.x += drone_state->velocity.x * dt;
    drone_state->position.y += drone_state->velocity.y * dt;
    drone_state->position.z += drone_state->velocity.z * dt;

    drone_state->altitude = sqrt(pow(drone_state->position.x, 2) + pow(drone_state->position.y, 2) + pow(drone_state->position.z, 2));

    drone_state->pitch = atan2(drone_state->velocity.y, drone_state->velocity.x);
    drone_state->roll = atan2(drone_state->velocity.z, sqrt(pow(drone_state->velocity.x, 2) + pow(drone_state->velocity.y, 2)));
}

void print_drone_state(DroneState* drone_state) {
    printf("Position: %.2f, %.2f, %.2f\n", drone_state->position.x, drone_state->position.y, drone_state->position.z);
    printf("Velocity: %.2f, %.2f, %.2f\n", drone_state->velocity.x, drone_state->velocity.y, drone_state->velocity.z);
    printf("Altitude: %.2f\n", drone_state->altitude);
    printf("Heading: %.2f\n", drone_state->heading);
    printf("Pitch: %.2f\n", drone_state->pitch * 180 / PI);
    printf("Roll: %.2f\n", drone_state->roll * 180 / PI);
}

int main() {
    DroneState drone_state = {0};

    double dt = 0.01;
    double throttle = 0.5;
    double pitch = 0;
    double roll = 0;

    while (true) {
        update_drone_state(&drone_state, dt);

        print_drone_state(&drone_state);

        if (drone_state.altitude < 0) {
            printf("CRASHED!\n");
            break;
        }
    }

    return 0;
}