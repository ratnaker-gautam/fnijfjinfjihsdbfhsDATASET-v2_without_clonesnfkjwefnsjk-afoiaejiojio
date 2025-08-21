//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: active
#include <stdio.h>
#include <math.h>

#define N 1024 // Number of samples
#define FS 44100 // Sampling frequency
#define Fc 1000 // Cutoff frequency
#define PI 3.14159265358979323846 // Pi

// Function to generate sine wave
void generateSineWave(double *wave, int length) {
    double freq = 440; // Frequency of the sine wave
    double t = 0.0;
    for (int i = 0; i < length; i++) {
        wave[i] = sin(2 * PI * freq * t);
        t += (double)i / FS;
    }
}

// Function to apply low pass filter
void lowPassFilter(double *wave, int length, double cutoff) {
    double b0 = 1.0 / (1.0 + exp(-2.0 * PI * cutoff / FS));
    double b1 = -2.0 * b0 * cos(2.0 * PI * cutoff / FS);
    double a1 = 1.0 - b1;

    double y1 = wave[0] * b0 + wave[1] * b1;
    double y2 = wave[1] * a1;

    for (int i = 2; i < length; i++) {
        double x2 = wave[i];
        double x1 = wave[i - 1];
        double y0 = x2 * b0 + x1 * b1 - y1 * a1;
        y1 = y2 + y0;
        y2 = y1 - y0;
        wave[i] = y1;
    }
}

int main() {
    double wave[N]; // Sine wave
    double filtered[N]; // Filtered sine wave

    // Generate sine wave
    generateSineWave(wave, N);

    // Apply low pass filter
    lowPassFilter(wave, N, Fc);

    // Save filtered wave to file
    FILE *fp = fopen("filtered_wave.txt", "w");
    if (fp == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    for (int i = 0; i < N; i++) {
        fprintf(fp, "%f\n", filtered[i]);
    }

    fclose(fp);

    return 0;
}