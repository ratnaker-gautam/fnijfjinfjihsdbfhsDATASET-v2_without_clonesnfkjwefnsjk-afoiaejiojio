//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: light-weight
//Include necessary libraries
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

//Define sample rate and number of samples
#define SAMPLE_RATE 44100
#define NUM_SAMPLES 44100

//Define function for generating a sine wave
void generate_sine_wave(double* wave, int num_samples) {
    int i;
    double frequency = 440; //Hz
    double amplitude = 0.5;
    double phase = 0;
    for(i = 0; i < num_samples; i++) {
        wave[i] = amplitude * sin(2 * M_PI * frequency * (i / SAMPLE_RATE) + phase);
    }
}

//Define function for applying a low-pass filter
void low_pass_filter(double* wave, int num_samples, double cutoff_frequency) {
    int i;
    double b = 2 * cutoff_frequency / SAMPLE_RATE;
    double a = 1 - b;
    for(i = 1; i < num_samples - 1; i++) {
        wave[i] = (b * wave[i-1] + 2 * wave[i] + b * wave[i+1]) / (2 + 2 * b);
    }
    wave[0] = wave[1];
    wave[num_samples - 1] = wave[num_samples - 2];
}

//Define main function
int main() {
    int i;
    double wave[NUM_SAMPLES];

    //Generate sine wave
    generate_sine_wave(wave, NUM_SAMPLES);

    //Apply low-pass filter
    low_pass_filter(wave, NUM_SAMPLES, 2000);

    //Print waveform
    for(i = 0; i < NUM_SAMPLES; i++) {
        printf("%f\n", wave[i]);
    }

    return 0;
}