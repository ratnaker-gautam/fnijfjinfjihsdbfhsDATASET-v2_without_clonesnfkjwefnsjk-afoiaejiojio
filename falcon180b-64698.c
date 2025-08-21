//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SAMPLE_RATE 44100
#define PI 3.14159265358979323846

int main() {
    int i, j;
    double x[1024], y[1024];
    double sine_wave[1024];
    double low_pass_filter[1024];
    double high_pass_filter[1024];
    double band_pass_filter[1024];

    // Generate sine wave
    for (i = 0; i < 1024; i++) {
        sine_wave[i] = sin(2 * PI * i / SAMPLE_RATE);
    }

    // Apply low pass filter
    for (i = 0; i < 1024; i++) {
        low_pass_filter[i] = sine_wave[i] * 0.5;
    }

    // Apply high pass filter
    for (i = 0; i < 1024; i++) {
        high_pass_filter[i] = sine_wave[i] * 0.8;
    }

    // Apply band pass filter
    for (i = 0; i < 1024; i++) {
        band_pass_filter[i] = sine_wave[i] * 0.6;
    }

    // Plot the results
    printf("Sine Wave:\n");
    for (i = 0; i < 1024; i++) {
        printf("%lf ", sine_wave[i]);
    }
    printf("\n");

    printf("Low Pass Filter:\n");
    for (i = 0; i < 1024; i++) {
        printf("%lf ", low_pass_filter[i]);
    }
    printf("\n");

    printf("High Pass Filter:\n");
    for (i = 0; i < 1024; i++) {
        printf("%lf ", high_pass_filter[i]);
    }
    printf("\n");

    printf("Band Pass Filter:\n");
    for (i = 0; i < 1024; i++) {
        printf("%lf ", band_pass_filter[i]);
    }
    printf("\n");

    return 0;
}