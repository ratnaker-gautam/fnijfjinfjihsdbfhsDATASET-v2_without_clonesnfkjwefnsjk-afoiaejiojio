//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define PI 3.14159265
#define MAX_TIME 100  // Total time for simulation
#define TIME_STEP 0.1 // Time increment for simulation

typedef struct {
    double mass;     // Mass of the object
    double spring;   // Spring constant
    double position; // Current position
    double velocity; // Current velocity
    double time;     // Time elapsed
} Oscillator;

void init_oscillator(Oscillator *osc, double mass, double spring, double position, double velocity) {
    osc->mass = mass;
    osc->spring = spring;
    osc->position = position;
    osc->velocity = velocity;
    osc->time = 0.0;
}

double acceleration(Oscillator *osc) {
    return -osc->spring / osc->mass * osc->position; // F = -kx => a = F/m
}

void update_oscillator(Oscillator *osc) {
    double acc = acceleration(osc);
    osc->velocity += acc * TIME_STEP;      // v = u + at
    osc->position += osc->velocity * TIME_STEP; // s = s + vt
    osc->time += TIME_STEP;
}

void print_state(Oscillator *osc) {
    printf("Time: %.2f s, Position: %.2f m, Velocity: %.2f m/s\n", 
            osc->time, osc->position, osc->velocity);
}

int main() {
    Oscillator osc;
    init_oscillator(&osc, 1.0, 10.0, 1.0, 0.0); // mass=1kg, spring constant=10N/m, initial position=1m, initial velocity=0m/s
    printf("Simple Harmonic Oscillator Simulation\n");
    printf("Mass: %.1f kg, Spring Constant: %.1f N/m\n\n", osc.mass, osc.spring);

    while (osc.time < MAX_TIME) {
        print_state(&osc);
        update_oscillator(&osc);
        usleep(100000); // Sleep for 0.1 seconds to simulate real-time
    }

    printf("Simulation complete.\n");
    return 0;
}