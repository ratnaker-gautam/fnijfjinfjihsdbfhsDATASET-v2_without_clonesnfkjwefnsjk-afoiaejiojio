//MISTRAL-7B DATASET v1.0 Category: Physics simulation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 40
#define MAX_PARTICLES 100

typedef struct {
    int x, y;
    float vx, vy;
} Particle;

void initParticles(Particle *particles) {
    for (int i = 0; i < MAX_PARTICLES; i++) {
        particles[i].x = rand() % WIDTH;
        particles[i].y = rand() % HEIGHT;
        particles[i].vx = rand() % 5 - 2;
        particles[i].vy = rand() % 5 - 2;
    }
}

void updateParticles(Particle *particles) {
    for (int i = 0; i < MAX_PARTICLES; i++) {
        // Update velocity due to gravity and collision
        particles[i].vy += 0.1;
        for (int j = 0; j < MAX_PARTICLES; j++) {
            if (&particles[i] == &particles[j] || abs(particles[i].x - particles[j].x) > WIDTH || abs(particles[i].y - particles[j].y) > HEIGHT)
                continue;

            float dx = particles[i].x - particles[j].x;
            float dy = particles[i].y - particles[j].y;
            float dist = sqrt(dx * dx + dy * dy);

            if (dist < sqrt(WIDTH * WIDTH + HEIGHT * HEIGHT)) {
                particles[i].vy -= 0.1;
                particles[j].vy -= 0.1;
            }
        }

        // Update position
        particles[i].x += particles[i].vx;
        particles[i].y += particles[i].vy;

        // Reset particle if goes out of bounds
        if (particles[i].y < 0 || particles[i].y >= HEIGHT) {
            particles[i].y = particles[i].y < 0 ? 0 : HEIGHT;
            particles[i].vy = -particles[i].vy;
        }
    }
}

void printParticles(Particle *particles) {
    for (int i = 0; i < MAX_PARTICLES; i++) {
        printf("(%d, %d) ", particles[i].x, particles[i].y);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    Particle particles[MAX_PARTICLES];
    initParticles(particles);

    int frame = 0;
    while (1) {
        updateParticles(particles);
        printf("\033[H\033[2J"); // Clear console
        printParticles(particles);
        frame++;
        if (frame % 100 == 0)
            printf("Frame: %d\n", frame);
        fflush(stdout);
        fflush(stdin);
        usleep(100000); // Sleep for 100ms
    }

    return 0;
}