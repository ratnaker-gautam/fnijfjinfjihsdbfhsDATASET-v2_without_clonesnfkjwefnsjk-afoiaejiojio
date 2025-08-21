//MISTRAL-7B DATASET v1.0 Category: Physics simulation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#define PI 3.14159265358979323846

#define MASS 1.0
#define SPRING_CONSTANT 100.0
#define DAMPING_COEFFICIENT 5.0
#define TIME_STEP 0.001
#define TIME_DURATION 10.0
#define MAX_ITERATIONS 100000

typedef struct {
    double x;
    double v;
} State;

void update_velocity(State *state, double k, double c, double m, double x_prev, double v_prev) {
    double a = (-k * state->x - c * state->v) / m;
    state->v += TIME_STEP * a;
}

void update_position(State *state, double x_prev) {
    state->x += TIME_STEP * state->v;
}

int main() {
    State state = {0.0, 0.0};
    double k = SPRING_CONSTANT / MASS;
    double c = DAMPING_COEFFICIENT / MASS;
    double x_prev = state.x;
    double v_prev = state.v;
    double time = 0.0;

    printf("Time\tPosition\tVelocity\n");

    for (int i = 0; i < MAX_ITERATIONS; i++) {
        update_velocity(&state, k, c, MASS, x_prev, v_prev);
        update_position(&state, x_prev);
        x_prev = state.x;
        v_prev = state.v;
        time += TIME_STEP;

        if (time > TIME_DURATION) {
            break;
        }

        printf("%f\t%f\t%f\n", time, state.x, state.v);
    }

    return 0;
}