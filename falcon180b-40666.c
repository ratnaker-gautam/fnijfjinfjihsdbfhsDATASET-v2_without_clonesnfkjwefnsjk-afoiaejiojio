//Falcon-180B DATASET v1.0 Category: Audio processing ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define SAMPLE_RATE 44100
#define NUM_SAMPLES 44100
#define DURATION 5
#define FREQUENCY 440
#define AMPLITUDE 0.5
#define FILTER_CUTOFF 2000

int main() {
    double t, dt, x, y, z;
    FILE *fp;
    int i;

    // Generate sine wave
    fp = fopen("sine.raw", "wb");
    if (fp == NULL) {
        printf("Error opening file sine.raw\n");
        exit(1);
    }
    for (i = 0; i < NUM_SAMPLES; i++) {
        t = i / SAMPLE_RATE;
        y = AMPLITUDE * sin(2 * M_PI * FREQUENCY * t);
        fwrite(&y, sizeof(double), 1, fp);
    }
    fclose(fp);

    // Apply low-pass filter
    fp = fopen("sine.raw", "rb");
    if (fp == NULL) {
        printf("Error opening file sine.raw\n");
        exit(1);
    }
    fp = fopen("filtered.raw", "wb");
    if (fp == NULL) {
        printf("Error opening file filtered.raw\n");
        exit(1);
    }
    for (i = 0; i < NUM_SAMPLES; i++) {
        fread(&y, sizeof(double), 1, fp);
        z = y * exp(-1.0 * dt / (2.0 * M_PI * FILTER_CUTOFF));
        fwrite(&z, sizeof(double), 1, fp);
    }
    fclose(fp);
    fclose(fp);

    // Play filtered audio
    system("afplay filtered.raw");

    // Wait for audio to finish playing
    printf("Press enter to exit...\n");
    scanf("%*c");

    return 0;
}