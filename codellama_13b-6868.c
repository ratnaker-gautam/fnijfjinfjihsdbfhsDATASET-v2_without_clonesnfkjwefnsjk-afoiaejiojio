//Code Llama-13B DATASET v1.0 Category: Physics simulation ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.67408e-11
#define PI 3.14159

typedef struct {
    double x, y, z;
} Vector3;

typedef struct {
    double mass;
    Vector3 position;
    Vector3 velocity;
    Vector3 acceleration;
} Body;

void initBody(Body* body, double mass, Vector3 position, Vector3 velocity) {
    body->mass = mass;
    body->position = position;
    body->velocity = velocity;
}

void updateBody(Body* body, double dt) {
    // Update velocity
    body->velocity.x += body->acceleration.x * dt;
    body->velocity.y += body->acceleration.y * dt;
    body->velocity.z += body->acceleration.z * dt;

    // Update position
    body->position.x += body->velocity.x * dt;
    body->position.y += body->velocity.y * dt;
    body->position.z += body->velocity.z * dt;
}

void updateAcceleration(Body* body, Body* other) {
    Vector3 r;
    r.x = other->position.x - body->position.x;
    r.y = other->position.y - body->position.y;
    r.z = other->position.z - body->position.z;

    double dist = sqrt(r.x * r.x + r.y * r.y + r.z * r.z);
    double F = G * body->mass * other->mass / dist;

    body->acceleration.x += F * r.x / dist;
    body->acceleration.y += F * r.y / dist;
    body->acceleration.z += F * r.z / dist;
}

void simulate(Body* body, Body* other, double dt, double t_end) {
    while (t_end > 0) {
        updateBody(body, dt);
        updateAcceleration(body, other);
        updateBody(other, dt);
        updateAcceleration(other, body);

        t_end -= dt;
    }
}

int main() {
    // Set up bodies
    Body body1, body2;
    initBody(&body1, 1.0, (Vector3){0, 0, 0}, (Vector3){0, 0, 0});
    initBody(&body2, 1.0, (Vector3){0, 0, 10}, (Vector3){0, 0, 0});

    // Simulate
    simulate(&body1, &body2, 0.01, 100);

    // Print results
    printf("Final position of body 1: (%f, %f, %f)\n", body1.position.x, body1.position.y, body1.position.z);
    printf("Final position of body 2: (%f, %f, %f)\n", body2.position.x, body2.position.y, body2.position.z);

    return 0;
}