//MISTRAL-7B DATASET v1.0 Category: Physics simulation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define N 1000
#define WIDTH 80
#define HEIGHT 20

typedef struct {
    double x, y, vx, vy, m;
} Particle;

void init_particles(Particle particles[]) {
    for (int i = 0; i < N; ++i) {
        particles[i].x = rand() % WIDTH;
        particles[i].y = rand() % HEIGHT;
        particles[i].vx = (rand() % 2) ? rand() % 5 - 2 : -(rand() % 5 - 2);
        particles[i].vy = (rand() % 2) ? rand() % 5 - 2 : -(rand() % 5 - 2);
        particles[i].m = rand() % 5 + 5;
    }
}

void update_particles(Particle particles[]) {
    for (int i = 0; i < N; ++i) {
        particles[i].x += particles[i].vx;
        particles[i].y += particles[i].vy;

        if (particles[i].y > HEIGHT) {
            particles[i].y = 0;
            particles[i].vy *= -1;
        }

        if (particles[i].x < 0 || particles[i].x > WIDTH) {
            particles[i].x = (particles[i].x < 0) ? WIDTH : 0;
            particles[i].vx *= -1;
        }

        for (int j = 0; j < N; ++j) {
            if (&particles[i] != &particles[j]) {
                double dx = particles[i].x - particles[j].x;
                double dy = particles[i].y - particles[j].y;
                double d = sqrt(dx * dx + dy * dy);

                if (d < 10) {
                    double f = 4 * M_PI * particles[i].m * particles[j].m / pow(d, 2);
                    particles[i].vx += f * dx / d;
                    particles[i].vy += f * dy / d;
                    particles[j].vx -= f * dx / d;
                    particles[j].vy -= f * dy / d;
                }
            }
        }
    }
}

void print_screen(Particle particles[]) {
    system("clear");
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            int particle_index = -1;
            for (int k = 0; k < N; ++k) {
                if (particles[k].x == j && particles[k].y == i) {
                    particle_index = k;
                    break;
                }
            }
            if (particle_index >= 0) {
                printf("%c", particles[particle_index].m > 1 ? '.' : ' ');
            } else {
                printf("%c", i == HEIGHT - 1 ? '#' : ' ');
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    Particle particles[N];

    init_particles(particles);

    clock_t start = clock();

    for (int i = 0; i < 100; ++i) {
        update_particles(particles);
        print_screen(particles);
        usleep(10000); // Adjust the sleep time for better visual effect
    }

    clock_t end = clock();
    double elapsed = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Simulation completed in %.2f seconds.\n", elapsed);

    return 0;
}