//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define GRAVITY 9.81
#define TIME_STEP 0.01

typedef struct {
    double x;
    double y;
    double vx;
    double vy;
} Particle;

void print_position(Particle *p) {
    printf("Particle Position: (%.2f, %.2f)\n", p->x, p->y);
}

void update_position(Particle *p) {
    p->x += p->vx * TIME_STEP;
    p->y += p->vy * TIME_STEP - 0.5 * GRAVITY * TIME_STEP * TIME_STEP;
    p->vy -= GRAVITY * TIME_STEP;  // Update vertical velocity due to gravity
}

void reset_particle(Particle *p) {
    p->x = 0;
    p->y = 100; // Start it at 100 meters above the ground
    p->vx = (rand() % 200 - 100) / 10.0; // Random horizontal velocity between -10 and 10 m/s
    p->vy = (rand() % 20 - 10) / 10.0; // Random vertical velocity between -1 and 1 m/s
}

int main() {
    srand(time(NULL));  // Seed for randomness
    Particle p;
    reset_particle(&p);
    
    int steps = 0;
    printf("Starting simulation...\n");
    
    while (p.y > 0) {
        print_position(&p);
        update_position(&p);
        steps++;
        usleep(100000); // Sleep for 0.1s to slow down the simulation
    }
    
    printf("Particle has hit the ground after %d steps.\n", steps);
    printf("Final Position: (%.2f, %.2f)\n", p.x, p.y);
    
    return 0;
}