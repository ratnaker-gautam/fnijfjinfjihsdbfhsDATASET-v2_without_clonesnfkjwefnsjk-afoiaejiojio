//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int id;
    int state;
    int position;
    int direction;
} particle;

void generate_particles(particle* particles, int num_particles, int width, int height) {
    for (int i = 0; i < num_particles; i++) {
        particles[i].id = i;
        particles[i].state = 0;
        particles[i].position = rand() % height;
        particles[i].direction = rand() % 2 * 2 - 1;
    }
}

void simulate_time_travel(particle* particles, int num_particles, int width, int height, int num_steps) {
    for (int t = 0; t < num_steps; t++) {
        for (int i = 0; i < num_particles; i++) {
            int new_position = particles[i].position + particles[i].direction;
            if (new_position < 0) {
                new_position = height - 1;
            } else if (new_position >= height) {
                new_position = 0;
            }
            if (t % 2 == 0) {
                particles[i].position = new_position;
            } else {
                particles[i].position = particles[i].position - particles[i].direction;
            }
        }
    }
}

void print_particles(particle* particles, int num_particles, int width, int height) {
    for (int i = 0; i < num_particles; i++) {
        int x = particles[i].position * width / height;
        int y = height - 1 - particles[i].position;
        printf("*");
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    int num_particles = 10;
    int width = 40;
    int height = 20;
    int num_steps = 100;
    particle particles[num_particles];
    generate_particles(particles, num_particles, width, height);
    simulate_time_travel(particles, num_particles, width, height, num_steps);
    print_particles(particles, num_particles, width, height);
    return 0;
}