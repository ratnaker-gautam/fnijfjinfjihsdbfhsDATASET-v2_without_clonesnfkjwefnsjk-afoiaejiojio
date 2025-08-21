//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define WIDTH 80
#define HEIGHT 20
#define TIME_STEP 0.1
#define GRAVITY 9.81

typedef struct {
    float x;
    float y;
    float vx;
    float vy;
} Particle;

void initializeParticle(Particle *p, float x, float y, float vx, float vy) {
    p->x = x;
    p->y = y;
    p->vx = vx;
    p->vy = vy;
}

void updateParticle(Particle *p, float dt) {
    p->vx += 0;  // No horizontal forces
    p->vy -= GRAVITY * dt; // Apply gravity

    p->x += p->vx * dt;
    p->y += p->vy * dt;

    // Bounce off the ground
    if (p->y < 0) {
        p->y = 0;
        p->vy = -p->vy * 0.8; // Dampen the bounce
    }

    // Bounce off the walls
    if (p->x < 0) {
        p->x = 0;
        p->vx = -p->vx;
    } else if (p->x > WIDTH - 1) {
        p->x = WIDTH - 1;
        p->vx = -p->vx;
    }
}

void draw(Particle *p) {
    system("clear"); // Clear the console

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (round(p->y) == i && round(p->x) == j) {
                printf("O"); // Draw the particle
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    Particle particle;
    initializeParticle(&particle, WIDTH / 2, HEIGHT / 2, 1.0, 15.0);

    int steps = (int)(5.0 / TIME_STEP); // Simulate for 5 seconds

    for (int i = 0; i < steps; i++) {
        updateParticle(&particle, TIME_STEP);
        draw(&particle);
        usleep(100000); // Sleep for 0.1 seconds
    }

    printf("Simulation finished.\n");
    return 0;
}