//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600
#define NUM_PARTICLES 10
#define TIME_STEP 0.01
#define GRAVITY 9.81
#define RESTITUTION 0.8 // Coefficient of restitution for collisions

typedef struct {
    float x, y;      // Particle position
    float vx, vy;    // Particle velocity
    float mass;      // Particle mass
    float radius;    // Particle radius
} Particle;

void initParticle(Particle *p) {
    p->x = rand() % WIDTH;
    p->y = rand() % HEIGHT;
    p->vx = ((float)rand() / RAND_MAX) * 20 - 10; // Random velocity
    p->vy = ((float)rand() / RAND_MAX) * 20 - 10; // Random velocity
    p->mass = (float)(rand() % 3 + 1); // Mass between 1 and 3
    p->radius = 10; // Fixed radius
}

void applyGravity(Particle *p) {
    p->vy += GRAVITY * TIME_STEP;
}

void updatePosition(Particle *p) {
    p->x += p->vx * TIME_STEP;
    p->y += p->vy * TIME_STEP;

    // Boundary collision detection
    if (p->x < 0 || p->x > WIDTH) {
        p->vx = -p->vx;
    }
    if (p->y < 0 || p->y > HEIGHT) {
        p->vy = -p->vy * RESTITUTION; // Apply restitution when bouncing off the ground
        if (p->y < 0) {
            p->y = 0; // Prevent going through the ground
        }
    }
}

void checkCollision(Particle *p1, Particle *p2) {
    float dx = p2->x - p1->x;
    float dy = p2->y - p1->y;
    float distance = sqrt(dx * dx + dy * dy);
    
    // Check if the particles are colliding
    if (distance < p1->radius + p2->radius) {
        // Calculate new velocities based on a simple elastic collision
        float normalX = dx / distance;
        float normalY = dy / distance;

        float relativeVelocityX = p2->vx - p1->vx;
        float relativeVelocityY = p2->vy - p1->vy;

        float velocityAlongNormal = relativeVelocityX * normalX + relativeVelocityY * normalY;

        if (velocityAlongNormal > 0) return; // They are moving apart

        // Calculate restitution
        float e = fmin(p1->mass, p2->mass) / fmax(p1->mass, p2->mass);
        float impulseMagnitude = (-(1 + e) * velocityAlongNormal) / (1 / p1->mass + 1 / p2->mass);

        p1->vx += (impulseMagnitude / p1->mass) * normalX;
        p1->vy += (impulseMagnitude / p1->mass) * normalY;
        p2->vx -= (impulseMagnitude / p2->mass) * normalX;
        p2->vy -= (impulseMagnitude / p2->mass) * normalY;

        // Move particles out of intersection
        float overlap = p1->radius + p2->radius - distance;
        p1->x -= normalX * overlap / 2;
        p1->y -= normalY * overlap / 2;
        p2->x += normalX * overlap / 2;
        p2->y += normalY * overlap / 2;
    }
}

void printParticles(Particle particles[]) {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        printf("Particle %d: Position (%.2f, %.2f), Velocity (%.2f, %.2f)\n",
               i, particles[i].x, particles[i].y, particles[i].vx, particles[i].vy);
    }
}

int main() {
    srand(time(NULL));
    Particle particles[NUM_PARTICLES];

    // Initialize particles
    for (int i = 0; i < NUM_PARTICLES; i++) {
        initParticle(&particles[i]);
    }

    // Main simulation loop
    for (int step = 0; step < 1000; step++) {
        // Apply gravity and update positions
        for (int i = 0; i < NUM_PARTICLES; i++) {
            applyGravity(&particles[i]);
            updatePosition(&particles[i]);
        }

        // Check for collisions
        for (int i = 0; i < NUM_PARTICLES; i++) {
            for (int j = i + 1; j < NUM_PARTICLES; j++) {
                checkCollision(&particles[i], &particles[j]);
            }
        }

        // Print particle states every 100 steps
        if (step % 100 == 0) {
            printf("Step %d:\n", step);
            printParticles(particles);
            printf("\n");
        }
    }

    return 0;
}