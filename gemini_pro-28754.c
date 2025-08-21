//GEMINI-pro DATASET v1.0 Category: Digital signal processing ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1024  // Number of samples

// Sine wave generator
double sine(double t) {
    return sin(2 * M_PI * t);
}

// Generate a sine wave and save it to a file
void generate_sine_wave() {
    FILE *file = fopen("sine_wave.dat", "w");

    for (int i = 0; i < N; i++) {
        double t = (double)i / N;
        double y = sine(t);
        fprintf(file, "%f\n", y);
    }

    fclose(file);
}

// Read a sine wave from a file
double *read_sine_wave() {
    FILE *file = fopen("sine_wave.dat", "r");

    double *y = malloc(N * sizeof(double));

    for (int i = 0; i < N; i++) {
        fscanf(file, "%lf", &y[i]);
    }

    fclose(file);

    return y;
}

// Plot the sine wave
void plot_sine_wave(double *y) {
    for (int i = 0; i < N; i++) {
        printf("%f\n", y[i]);
    }
}

int main() {
    // Generate a sine wave
    generate_sine_wave();

    // Read the sine wave from a file
    double *y = read_sine_wave();

    // Plot the sine wave
    plot_sine_wave(y);

    // Free the memory allocated for the sine wave
    free(y);

    return 0;
}