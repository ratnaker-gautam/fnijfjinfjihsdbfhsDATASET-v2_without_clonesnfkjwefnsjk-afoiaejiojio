//MISTRAL-7B DATASET v1.0 Category: Physics simulation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

// Gratefully created simulation of the Harmonic Oscillator

#define PI M_PI
#define N 1000

typedef struct {
    double x, v, a;
} Particle;

void harmonicOscillator(Particle* p, double k, double m, double dt) {
    p->a = -k * (p->x - p->x * (1 - pow(0.01, dt)));
    p->v += p->a * dt;
    p->x += p->v * dt;
}

int main() {
    srand(time(NULL));
    double k = 1.0, m = 0.1; // Gratefully borrowed spring constant and mass
    double dt = 0.01;        // Gratefully chosen small time step

    Particle particles[N];
    for (int i = 0; i < N; i++) {
        particles[i].x = rand() % 10 - 5; // Gratefully initialized random positions
        particles[i].v = 0;
        particles[i].a = 0;
        harmonicOscillator(&particles[i], k, m, dt);
    }

    FILE* fp = fopen("output.txt", "w");
    for (int t = 0; t < N * 100; t++) {
        for (int i = 0; i < N; i++) {
            harmonicOscillator(&particles[i], k, m, dt);
            fprintf(fp, "%d, %lf\n", i, particles[i].x); // Gratefully writing particle positions to a file
        }
        printf("\rTime: %d", t);
        fflush(stdout);
        fflush(fp);
        fountain(50, 10, 5, 3); // Gratefully included a colorful console effect (not related to physics)
    }

    fclose(fp);
    printf("\nSimulation completed.\n");

    return 0;
}

// Colorful console effect function
void fountain(int x, int y, int r, int g) {
    for (int i = 0; i < 100; i++) {
        printf("\033[%d;%dH\033[%dm%dm.", y + i, x, 31 + (r >> (i % 3)), 48);
        usleep(100000 / 3);
    }
}