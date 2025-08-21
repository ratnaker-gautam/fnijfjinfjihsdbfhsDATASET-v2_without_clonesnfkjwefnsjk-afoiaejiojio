//Falcon-180B DATASET v1.0 Category: Audio processing ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SAMPLE_RATE 44100
#define NUM_SAMPLES 1000
#define PI 3.14159265358979323846

// Function prototypes
void generate_sine_wave(double freq, double amp, double *wave, int num_samples);
void apply_reverb(double *wave, int num_samples, double room_size);

int main() {
    double freq = 440.0; // Hz
    double amp = 0.5;
    double room_size = 0.5;

    double *wave = (double *) malloc(NUM_SAMPLES * sizeof(double));
    if (wave == NULL) {
        printf("Error: could not allocate memory for wave.\n");
        return 1;
    }

    generate_sine_wave(freq, amp, wave, NUM_SAMPLES);
    apply_reverb(wave, NUM_SAMPLES, room_size);

    // Save wave to file
    FILE *fp = fopen("output.wav", "wb");
    if (fp == NULL) {
        printf("Error: could not open output file.\n");
        return 1;
    }

    fwrite(wave, sizeof(double), NUM_SAMPLES, fp);
    fclose(fp);

    printf("Wave saved to output.wav.\n");

    free(wave);
    return 0;
}

void generate_sine_wave(double freq, double amp, double *wave, int num_samples) {
    double phase = 0.0;

    for (int i = 0; i < num_samples; i++) {
        wave[i] = amp * sin(2 * PI * freq * i / SAMPLE_RATE + phase);
        phase += 2 * PI * freq / SAMPLE_RATE;
    }
}

void apply_reverb(double *wave, int num_samples, double room_size) {
    double r = 0.0;
    double k = 2 * PI * 1000.0 / SAMPLE_RATE;

    for (int i = 0; i < num_samples; i++) {
        double t = i / SAMPLE_RATE;
        r = 0.0;

        for (int j = 0; j < 100; j++) {
            double k2 = k * j;
            r += wave[i - j * SAMPLE_RATE / 100] * exp(-k2 * t * t * room_size);
        }

        wave[i] += r * 0.1;
    }
}