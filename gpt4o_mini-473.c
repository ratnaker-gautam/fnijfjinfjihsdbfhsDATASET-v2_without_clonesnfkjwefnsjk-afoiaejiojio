//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <unistd.h>

#define WIDTH 40
#define HEIGHT 20
#define GRAVITY 0.1
#define AIR_RESISTANCE 0.02
#define DT 0.1

typedef struct {
    float x;
    float y;
    float vx;
    float vy;
    int isActive;
} Particle;

void initializeParticle(Particle *p, float startX, float startY, float startVx, float startVy) {
    p->x = startX;
    p->y = startY;
    p->vx = startVx;
    p->vy = startVy;
    p->isActive = 1;
}

void updateParticle(Particle *p) {
    if (p->isActive) {
        p->vy += GRAVITY; // Gravity effect
        p->vx *= (1 - AIR_RESISTANCE); // Air resistance effect
        p->vy *= (1 - AIR_RESISTANCE); // Air resistance effect
        
        p->x += p->vx * DT;
        p->y += p->vy * DT;

        if (p->y >= HEIGHT) { // Check for ground
            p->y = HEIGHT;
            p->vy = -p->vy * 0.5; // Bounce back with reduced velocity
        }

        if (p->y < 0) { // Check for ceiling
            p->y = 0;
            p->vy = 0;
        }

        if (p->x <= 0 || p->x >= WIDTH) { // Check boundaries
            p->isActive = 0; // Disable particle if it goes out of bounds
        }
    }
}

void render(Particle *p) {
    system("clear"); // Clear the terminal

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == (int)p->y && j == (int)p->x) {
                printf("O"); // Draw particle
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    Particle particle;
    
    // Initialize particle in the middle of the screen with a velocity
    initializeParticle(&particle, WIDTH / 2, 0, 1.0, 0);

    printf("Welcome to the Particle Physics Simulator!\n");
    printf("Watch the particle fall and bounce on the ground!\n");
    
    while (particle.isActive) {
        updateParticle(&particle);
        render(&particle);
        usleep(100000); // Sleep for 0.1 seconds to slow down the simulation
    }

    printf("The particle has finished its journey. Thanks for watching!\n");
    return 0;
}