//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define WIDTH 80
#define HEIGHT 20
#define GRAVITY 0.1
#define AIR_RESISTANCE 0.01
#define TIME_STEP 0.1

typedef struct {
    float x, y;       // Position
    float vx, vy;     // Velocity
    char symbol;      // Character representing the object
} Particle;

void initializeParticle(Particle* p, float x, float y, float vx, float vy, char symbol) {
    p->x = x;
    p->y = y;
    p->vx = vx;
    p->vy = vy;
    p->symbol = symbol;
}

void updateParticle(Particle* p) {
    // Apply gravity
    p->vy += GRAVITY;
    
    // Apply air resistance
    p->vx -= p->vx * AIR_RESISTANCE;
    p->vy -= p->vy * AIR_RESISTANCE;

    // Update position
    p->x += p->vx * TIME_STEP;
    p->y += p->vy * TIME_STEP;

    // Check for ground collision
    if (p->y >= HEIGHT - 1) {
        p->y = HEIGHT - 1;
        p->vy *= -0.5; // Bounce with reduced velocity
    }

    // Check for wall collisions
    if (p->x < 0) {
        p->x = 0;
        p->vx *= -0.5; // Bounce with reduced velocity
    } else if (p->x >= WIDTH) {
        p->x = WIDTH - 1;
        p->vx *= -0.5; // Bounce with reduced velocity
    }
}

void render(Particle* p) {
    system("clear"); // Clear the console
    char screen[HEIGHT][WIDTH];
    
    // Fill screen with spaces
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            screen[i][j] = ' ';
        }
    }
    
    // Draw the particle
    if ((int)p->y < HEIGHT && (int)p->x < WIDTH) {
        screen[(int)p->y][(int)p->x] = p->symbol;
    }

    // Print the screen
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            printf("%c", screen[i][j]);
        }
        printf("\n");
    }
}

int main() {
    Particle p;
    initializeParticle(&p, WIDTH / 2, 0, 1.0, 0, '*');

    while (1) {
        updateParticle(&p);
        render(&p);
        usleep(100000); // Sleep for 100 milliseconds
    }

    return 0;
}