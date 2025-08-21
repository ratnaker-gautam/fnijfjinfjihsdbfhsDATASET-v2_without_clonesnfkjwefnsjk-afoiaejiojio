//LLAMA2-13B DATASET v1.0 Category: Physics simulation ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define N 1000
#define SPEED 5

typedef struct {
    int x;
    int y;
} particle_t;

typedef struct {
    particle_t particles[N];
} system_t;

void init_system(system_t *sys) {
    for (int i = 0; i < N; i++) {
        sys->particles[i].x = (rand() % 100) - 50;
        sys->particles[i].y = (rand() % 100) - 50;
    }
}

void update_particles(system_t *sys) {
    for (int i = 0; i < N; i++) {
        int new_x = sys->particles[i].x + SPEED * (rand() % 2 - 0.5);
        int new_y = sys->particles[i].y + SPEED * (rand() % 2 - 0.5);
        if (new_x < 0 || new_x >= 100 || new_y < 0 || new_y >= 100) {
            sys->particles[i].x = (rand() % 100) - 50;
            sys->particles[i].y = (rand() % 100) - 50;
        } else {
            sys->particles[i].x = new_x;
            sys->particles[i].y = new_y;
        }
    }
}

void draw_particles(system_t *sys) {
    for (int i = 0; i < N; i++) {
        printf("{%d, %d}", sys->particles[i].x, sys->particles[i].y);
    }
    printf("\n");
}

int main() {
    system_t sys;
    init_system(&sys);

    for (int i = 0; i < 1000; i++) {
        update_particles(&sys);
        draw_particles(&sys);
    }

    return 0;
}