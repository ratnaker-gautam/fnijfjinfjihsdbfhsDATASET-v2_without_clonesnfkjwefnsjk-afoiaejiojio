//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <complex.h>
#include <stdbool.h>
#include <assert.h>
#include <errno.h>
#include <inttypes.h>
#include <locale.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <setjmp.h>
#include <limits.h>
#include <float.h>
#include <stddef.h>
#include <signal.h>
#include <wchar.h>
#include <wctype.h>
#include <locale.h>
#include <stddef.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <setjmp.h>
#include <limits.h>
#include <float.h>
#define MAX_PLANETS 100
typedef struct {
    double mass;
    double x, y, z;
    double vx, vy, vz;
} planet;
typedef struct {
    double t;
    planet planets[MAX_PLANETS];
    int n_planets;
} sim_state;
void evolve_step(sim_state *state) {
    double dt = state->t / 1000.0;
    double G = 6.674e-11;
    for (int i = 0; i < state->n_planets; i++) {
        double ax = 0, ay = 0, az = 0;
        for (int j = 0; j < state->n_planets; j++) {
            if (i == j) continue;
            double dx = state->planets[j].x - state->planets[i].x;
            double dy = state->planets[j].y - state->planets[i].y;
            double dz = state->planets[j].z - state->planets[i].z;
            double r = sqrt(dx*dx + dy*dy + dz*dz);
            double m = state->planets[j].mass;
            ax += G * m * dx / pow(r, 3);
            ay += G * m * dy / pow(r, 3);
            az += G * m * dz / pow(r, 3);
        }
        state->planets[i].vx += ax * dt;
        state->planets[i].vy += ay * dt;
        state->planets[i].vz += az * dt;
        state->planets[i].x += state->planets[i].vx * dt;
        state->planets[i].y += state->planets[i].vy * dt;
        state->planets[i].z += state->planets[i].vz * dt;
    }
    state->t += dt;
}
int main(void) {
    sim_state state;
    state.t = 0.0;
    state.n_planets = 10;
    for (int i = 0; i < state.n_planets; i++) {
        state.planets[i].mass = 1e24;
        state.planets[i].x = rand() / (double)RAND_MAX * 1e12;
        state.planets[i].y = rand() / (double)RAND_MAX * 1e12;
        state.planets[i].z = rand() / (double)RAND_MAX * 1e12;
        state.planets[i].vx = rand() / (double)RAND_MAX * 1e3;
        state.planets[i].vy = rand() / (double)RAND_MAX * 1e3;
        state.planets[i].vz = rand() / (double)RAND_MAX * 1e3;
    }
    for (int i = 0; i < 100000; i++) {
        evolve_step(&state);
    }
    for (int i = 0; i < state.n_planets; i++) {
        printf("%f %f %f\n", state.planets[i].x, state.planets[i].y, state.planets[i].z);
    }
    return 0;
}