//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the length of the signal
#define N 1000

// Define the sampling frequency
#define fs 44100

// Define the frequency of the sine wave
#define f 440

// Define the time vector
int t[N];

// Define the sine wave signal
double x[N];

// Define the time step
double dt = 1.0 / fs;

// Define the time constant
double tau = 0.1;

// Define the envelope function
double envelope(double t) {
    return (1 - exp(-t / tau));
}

// Define the function to generate the signal
void generate_signal() {
    int i;
    double t0 = 0.0;
    for (i = 0; i < N; i++) {
        t[i] = t0;
        t0 += dt;
        x[i] = sin(2 * M_PI * f * t0) * envelope(t0);
    }
}

// Define the function to plot the signal
void plot_signal() {
    int i;
    for (i = 0; i < N; i++) {
        printf("%d %f\n", t[i], x[i]);
    }
}

// Define the main function
int main() {
    generate_signal();
    plot_signal();
    return 0;
}