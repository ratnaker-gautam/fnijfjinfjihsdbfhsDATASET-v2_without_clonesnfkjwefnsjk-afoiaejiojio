//Falcon-180B DATASET v1.0 Category: Audio processing ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>

#define SAMPLE_RATE 44100 // Sample rate in Hz
#define BUFFER_SIZE 1024 // Buffer size in samples
#define PI 3.14159265358979323846

typedef struct {
    double frequency;
    double amplitude;
    double phase;
} Signal;

void generate_sine_wave(double* buffer, int buffer_size, Signal signal) {
    double sample_rate = SAMPLE_RATE;
    double two_pi = 2 * PI;
    int i;

    for (i = 0; i < buffer_size; i++) {
        double t = (double)i / sample_rate;
        double y = signal.amplitude * sin(two_pi * signal.frequency * t + signal.phase);
        buffer[i] = y;
    }
}

void add_signals(double* buffer, int buffer_size, int num_signals, Signal* signals) {
    int i;

    for (i = 0; i < num_signals; i++) {
        generate_sine_wave(buffer, buffer_size, signals[i]);
    }
}

int main() {
    int buffer_size = BUFFER_SIZE;
    int num_signals = 3;
    Signal signals[3];
    double buffer[BUFFER_SIZE];

    signals[0].frequency = 440;
    signals[0].amplitude = 0.5;
    signals[0].phase = 0;

    signals[1].frequency = 880;
    signals[1].amplitude = 0.3;
    signals[1].phase = 0;

    signals[2].frequency = 1320;
    signals[2].amplitude = 0.2;
    signals[2].phase = 0;

    int i;

    for (i = 0; i < num_signals; i++) {
        generate_sine_wave(buffer, buffer_size, signals[i]);
    }

    for (i = 0; i < buffer_size; i++) {
        printf("%f\n", buffer[i]);
    }

    return 0;
}