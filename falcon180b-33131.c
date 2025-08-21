//Falcon-180B DATASET v1.0 Category: Audio processing ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define SAMPLE_RATE 44100
#define BUFFER_SIZE 1024

typedef struct {
    double freq;
    double phase;
    double phase_inc;
} Oscillator;

void init_oscillator(Oscillator* osc, double freq) {
    osc->freq = freq;
    osc->phase = 0;
    osc->phase_inc = 2 * M_PI * freq / SAMPLE_RATE;
}

double get_oscillator_sample(Oscillator* osc) {
    double sample = sin(osc->phase);
    osc->phase += osc->phase_inc;
    if (osc->phase >= 2 * M_PI) {
        osc->phase -= 2 * M_PI;
    }
    return sample;
}

void process_buffer(double* buffer, size_t size, Oscillator* osc) {
    for (size_t i = 0; i < size; ++i) {
        double sample = get_oscillator_sample(osc);
        buffer[i] = sample;
    }
}

int main() {
    srand(time(NULL));

    Oscillator osc;
    init_oscillator(&osc, 440);

    FILE* fp = fopen("output.raw", "wb");
    if (fp == NULL) {
        fprintf(stderr, "Could not open output file.\n");
        return 1;
    }

    double buffer[BUFFER_SIZE];
    for (int i = 0; i < BUFFER_SIZE; ++i) {
        double sample = get_oscillator_sample(&osc);
        buffer[i] = sample;
    }

    fwrite(buffer, sizeof(double), BUFFER_SIZE, fp);
    fclose(fp);

    return 0;
}