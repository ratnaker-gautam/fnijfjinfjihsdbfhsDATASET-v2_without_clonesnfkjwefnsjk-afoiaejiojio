//Falcon-180B DATASET v1.0 Category: Audio processing ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SAMPLE_RATE 44100
#define PI 3.14159265359

typedef struct {
    float freq;
    float amp;
    float phase;
} oscillator;

typedef struct {
    int size;
    float *data;
} buffer;

void init_oscillator(oscillator *osc, float freq, float amp) {
    osc->freq = freq;
    osc->amp = amp;
    osc->phase = 0.0;
}

float oscillate(oscillator *osc) {
    float sample = 0.0;
    float phase_inc = osc->freq / SAMPLE_RATE;
    osc->phase += phase_inc;
    while (osc->phase >= PI) {
        osc->phase -= PI;
    }
    while (osc->phase < 0.0) {
        osc->phase += PI;
    }
    sample = osc->amp * sin(osc->phase);
    return sample;
}

void fill_buffer(buffer *buf, float (*func)(void *), void *data) {
    int i;
    for (i = 0; i < buf->size; i++) {
        float sample = func(data);
        buf->data[i] = sample;
    }
}

int main() {
    int i;
    oscillator osc;
    buffer buf;

    // Initialize oscillator
    init_oscillator(&osc, 440.0, 0.5);

    // Create buffer
    buf.size = SAMPLE_RATE;
    buf.data = malloc(buf.size * sizeof(float));

    // Fill buffer with sine wave
    fill_buffer(&buf, oscillate, &osc);

    // Print buffer contents
    for (i = 0; i < buf.size; i++) {
        printf("%f\n", buf.data[i]);
    }

    // Free buffer memory
    free(buf.data);

    return 0;
}