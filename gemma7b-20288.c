//Gemma-7B DATASET v1.0 Category: Weather simulation ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIM_TIME 1000
#define MAX_PARTICLES 1000

typedef struct Particle {
    int x, y, z;
    float r, g, b;
    float speed_x, speed_y, speed_z;
} Particle;

Particle particles[MAX_PARTICLES];

void initialize_particles() {
    for (int i = 0; i < MAX_PARTICLES; i++) {
        particles[i].x = rand() % MAX_SIM_TIME;
        particles[i].y = rand() % MAX_SIM_TIME;
        particles[i].z = rand() % MAX_SIM_TIME;

        particles[i].r = (rand() % 256) / 255.0f;
        particles[i].g = (rand() % 256) / 255.0f;
        particles[i].b = (rand() % 256) / 255.0f;

        particles[i].speed_x = (rand() % 10) - 5.0f;
        particles[i].speed_y = (rand() % 10) - 5.0f;
        particles[i].speed_z = (rand() % 10) - 5.0f;
    }
}

void simulate_particles() {
    for (int i = 0; i < MAX_PARTICLES; i++) {
        particles[i].x += particles[i].speed_x * 0.01f * MAX_SIM_TIME;
        particles[i].y += particles[i].speed_y * 0.01f * MAX_SIM_TIME;
        particles[i].z += particles[i].speed_z * 0.01f * MAX_SIM_TIME;

        if (particles[i].x > MAX_SIM_TIME || particles[i].x < 0) {
            particles[i].speed_x *= -1;
        }
        if (particles[i].y > MAX_SIM_TIME || particles[i].y < 0) {
            particles[i].speed_y *= -1;
        }
        if (particles[i].z > MAX_SIM_TIME || particles[i].z < 0) {
            particles[i].speed_z *= -1;
        }
    }
}

int main() {
    initialize_particles();
    simulate_particles();

    return 0;
}