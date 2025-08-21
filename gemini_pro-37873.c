//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define M_PI 3.14159265358979323846

typedef struct {
    double x, y, z;
} Vector3D;

typedef struct {
    double mass;
    Vector3D position;
    Vector3D velocity;
    Vector3D acceleration;
} Particle;

void initParticle(Particle *particle, double mass, double x, double y, double z) {
    particle->mass = mass;
    particle->position.x = x;
    particle->position.y = y;
    particle->position.z = z;
    particle->velocity.x = 0.0;
    particle->velocity.y = 0.0;
    particle->velocity.z = 0.0;
    particle->acceleration.x = 0.0;
    particle->acceleration.y = 0.0;
    particle->acceleration.z = 0.0;
}

void updateParticle(Particle *particle, double dt) {
    particle->velocity.x += particle->acceleration.x * dt;
    particle->velocity.y += particle->acceleration.y * dt;
    particle->velocity.z += particle->acceleration.z * dt;
    particle->position.x += particle->velocity.x * dt;
    particle->position.y += particle->velocity.y * dt;
    particle->position.z += particle->velocity.z * dt;
}

void calculateForce(Particle *particle1, Particle *particle2, double G) {
    double dx = particle1->position.x - particle2->position.x;
    double dy = particle1->position.y - particle2->position.y;
    double dz = particle1->position.z - particle2->position.z;
    double r = sqrt(dx * dx + dy * dy + dz * dz);
    double f = G * particle1->mass * particle2->mass / (r * r);
    particle1->acceleration.x -= f * dx / r;
    particle1->acceleration.y -= f * dy / r;
    particle1->acceleration.z -= f * dz / r;
}

void simulatePhysics(Particle *particles, int numParticles, double dt, double G) {
    for (int i = 0; i < numParticles; i++) {
        for (int j = i + 1; j < numParticles; j++) {
            calculateForce(&particles[i], &particles[j], G);
        }
    }
    for (int i = 0; i < numParticles; i++) {
        updateParticle(&particles[i], dt);
    }
}

int main() {
    const int numParticles = 100;
    const double dt = 0.01;
    const double G = 6.67408e-11;
    Particle particles[numParticles];
    for (int i = 0; i < numParticles; i++) {
        initParticle(&particles[i], 1.0, rand() % 100, rand() % 100, rand() % 100);
    }
    for (int i = 0; i < 1000; i++) {
        simulatePhysics(particles, numParticles, dt, G);
    }
    for (int i = 0; i < numParticles; i++) {
        printf("Particle %d: x = %.2f, y = %.2f, z = %.2f\n", i, particles[i].position.x, particles[i].position.y, particles[i].position.z);
    }
    return 0;
}