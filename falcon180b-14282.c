//Falcon-180B DATASET v1.0 Category: Audio processing ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SAMPLE_RATE 44100
#define PI 3.14159265358979323846

typedef struct {
    int freq;
    double phase;
    double amp;
} Oscillator;

void init_oscillator(Oscillator *osc, int freq) {
    osc->freq = freq;
    osc->phase = 0.0;
    osc->amp = 0.5;
}

double oscillate(Oscillator *osc) {
    double sample = sin(osc->phase);
    osc->phase += 2.0 * PI * osc->freq / SAMPLE_RATE;
    if (osc->phase >= 2.0 * PI) {
        osc->phase -= 2.0 * PI;
    }
    return sample * osc->amp;
}

int main() {
    int i;
    double sample_rate = SAMPLE_RATE;
    int num_samples = 44100;
    double *buffer = malloc(num_samples * sizeof(double));

    Oscillator osc1, osc2;
    init_oscillator(&osc1, 440);
    init_oscillator(&osc2, 880);

    for (i = 0; i < num_samples; i++) {
        double sample1 = oscillate(&osc1);
        double sample2 = oscillate(&osc2);
        double mix = (sample1 + sample2) / 2.0;
        buffer[i] = mix;
    }

    FILE *fp = fopen("output.wav", "wb");
    if (fp == NULL) {
        printf("Error: could not open output file.\n");
        exit(1);
    }

    fwrite(buffer, sizeof(double), num_samples, fp);
    fclose(fp);

    free(buffer);
    return 0;
}