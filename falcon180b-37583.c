//Falcon-180B DATASET v1.0 Category: Classical Circuit Simulator ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265358979323846

typedef struct {
    double x, y, z;
} Vector3;

typedef struct {
    Vector3 position;
    Vector3 velocity;
    Vector3 acceleration;
    double mass;
} Particle;

void init_particle(Particle* particle) {
    particle->position.x = rand() % 100;
    particle->position.y = rand() % 100;
    particle->position.z = rand() % 100;
    particle->velocity.x = 0.0;
    particle->velocity.y = 0.0;
    particle->velocity.z = 0.0;
    particle->acceleration.x = 0.0;
    particle->acceleration.y = 0.0;
    particle->acceleration.z = 0.0;
    particle->mass = 1.0;
}

void update_particle(Particle* particle, double dt) {
    particle->acceleration.x = 0.0;
    particle->acceleration.y = 0.0;
    particle->acceleration.z = -9.81;
    particle->velocity.x += particle->acceleration.x * dt;
    particle->velocity.y += particle->acceleration.y * dt;
    particle->velocity.z += particle->acceleration.z * dt;
    particle->position.x += particle->velocity.x * dt;
    particle->position.y += particle->velocity.y * dt;
    particle->position.z += particle->velocity.z * dt;
}

void print_particle(Particle* particle) {
    printf("Position: (%f, %f, %f)\n", particle->position.x, particle->position.y, particle->position.z);
    printf("Velocity: (%f, %f, %f)\n", particle->velocity.x, particle->velocity.y, particle->velocity.z);
    printf("Acceleration: (%f, %f, %f)\n", particle->acceleration.x, particle->acceleration.y, particle->acceleration.z);
    printf("Mass: %f\n", particle->mass);
}

int main() {
    srand(time(NULL));
    Particle particle;
    init_particle(&particle);
    printf("Initial particle:\n");
    print_particle(&particle);
    double dt = 0.01;
    for (int i = 0; i < 100; i++) {
        update_particle(&particle, dt);
        printf("Particle at %d seconds:\n", i);
        print_particle(&particle);
    }
    return 0;
}