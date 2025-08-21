//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600
#define GRAVITY 9.8
#define DT 0.01

typedef struct {
    float x;
    float y;
    float vx;
    float vy;
} Particle;

void initialize_particle(Particle* p, float x, float y, float vx, float vy) {
    p->x = x;
    p->y = y;
    p->vx = vx;
    p->vy = vy;
}

void update_particle(Particle* p) {
    p->vy -= GRAVITY * DT;  // Acceleration due to gravity
    p->x += p->vx * DT;
    p->y += p->vy * DT;

    // Bounce off ground
    if (p->y < 0) {
        p->y = 0;
        p->vy = -0.8 * p->vy;  // simulate loss of energy on bounce
    }
}

void display_particle(const Particle* p) {
    printf("Particle Position: (%.2f, %.2f)\n", p->x, p->y);
}

int main() {
    Particle particle;
    initialize_particle(&particle, WINDOW_WIDTH / 2, WINDOW_HEIGHT - 50, 20.0f, 50.0f);
    
    printf("Welcome to the Particle Physics Simulation!\n");
    printf("A particle will be launched from the mid-air and affected by gravity.\n");
    printf("Watch its movement!\n\n");

    float timeElapsed = 0.0f;
    while (timeElapsed < 10.0f) {
        update_particle(&particle);
        display_particle(&particle);

        // Sleep for a brief moment to make the output more readable
        struct timespec ts = {0, 200000000}; // 200ms
        nanosleep(&ts, NULL);

        timeElapsed += DT;
    }

    printf("\nSimulation Complete! Thanks for Watching!\n");

    return 0;
}