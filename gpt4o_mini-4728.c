//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define WIDTH 80
#define HEIGHT 20
#define GRAVITY 0.1

typedef struct {
    double x, y;   // Position
    double vx, vy; // Velocity
} Particle;

void updateParticle(Particle* p) {
    p->vx *= 0.99; // Simulate air resistance
    p->vy += GRAVITY; // Apply gravity
    p->x += p->vx;
    p->y += p->vy;

    // Bounce off the ground
    if (p->y >= HEIGHT) {
        p->y = HEIGHT;
        p->vy *= -0.8; // Elastic collision
    }

    // Bounce off the walls
    if (p->x >= WIDTH) {
        p->x = WIDTH;
        p->vx *= -1;
    } else if (p->x < 0) {
        p->x = 0;
        p->vx *= -1;
    }
}

void drawParticle(Particle* p) {
    int x = (int)p->x;
    int y = (int)p->y;
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == y && j == x) {
                printf("O"); // Draw the particle
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    Particle p = {WIDTH / 2, HEIGHT / 2, 2.0, 0.0}; // Initialize particle
    char command;

    while (1) {
        system("clear"); // Clear the screen
        drawParticle(&p); // Draw the particle
        printf("Velocity: (%.2f, %.2f)\n", p.vx, p.vy);
        printf("Controls: < - left, > - right, q - quit\n");
        
        if (read(STDIN_FILENO, &command, 1) == -1) {
            perror("read");
        }

        switch (command) {
            case '<':
                p.vx -= 0.5; // Move left
                break;
            case '>':
                p.vx += 0.5; // Move right
                break;
            case 'q':
                exit(0); // Quit
                break;
        }

        updateParticle(&p); // Update particle
        usleep(100000); // Delay for 0.1 seconds
    }
    return 0;
}