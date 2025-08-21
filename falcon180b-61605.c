//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1024 // Number of samples
#define FS 44100 // Sampling frequency in Hz

// Define a function to generate a sine wave
void generate_sine_wave(float *wave, float freq, float amp, float phase, int length) {
    for (int i = 0; i < length; i++) {
        wave[i] = amp * sin(2 * M_PI * freq * i / FS + phase);
    }
}

// Define a function to apply a low-pass filter
void low_pass_filter(float *wave, float cutoff_freq, int length) {
    const float pi = M_PI;
    float b0 = 1.0 / (1.0 + pi * cutoff_freq / FS);
    float b1 = -2.0 * b0;
    float b2 = b0;
    float a0 = 1.0 + b1;
    float a1 = -2.0 * b1;
    float a2 = b2;
    float xn1 = 0.0, xn2 = 0.0, yn1 = 0.0, yn2 = 0.0;
    for (int i = 0; i < length; i++) {
        float xn = wave[i];
        float yn = (b0 * xn + b1 * xn1 + b2 * xn2 - a1 * yn1 - a2 * yn2) / a0;
        wave[i] = yn;
        xn2 = xn1;
        xn1 = xn;
        yn2 = yn1;
        yn1 = yn;
    }
}

int main() {
    // Generate a sine wave
    float wave[N];
    float freq = 440; // Frequency in Hz
    float amp = 0.5; // Amplitude
    float phase = 0; // Phase shift in radians
    generate_sine_wave(wave, freq, amp, phase, N);

    // Apply low-pass filter
    const float cutoff_freq = 1000; // Cutoff frequency in Hz
    low_pass_filter(wave, cutoff_freq, N);

    // Save the filtered wave to a file
    FILE *fp;
    fp = fopen("filtered_wave.raw", "wb");
    if (!fp) {
        printf("Error: Could not open file.\n");
        exit(1);
    }
    fwrite(wave, sizeof(float), N, fp);
    fclose(fp);

    return 0;
}