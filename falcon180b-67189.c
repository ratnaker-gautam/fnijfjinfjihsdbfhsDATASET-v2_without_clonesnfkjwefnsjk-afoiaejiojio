//Falcon-180B DATASET v1.0 Category: Audio processing ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define SAMPLE_RATE 44100
#define PI 3.14159265358979323846

typedef struct {
    float phase;
    float freq;
    float amp;
} Oscillator;

void init_oscillator(Oscillator* osc, float freq, float amp) {
    osc->phase = 0.0;
    osc->freq = freq;
    osc->amp = amp;
}

float oscillate(Oscillator* osc) {
    float sample = sin(osc->phase);
    osc->phase += osc->freq / SAMPLE_RATE;
    if (osc->phase >= 2.0 * PI) {
        osc->phase -= 2.0 * PI;
    }
    return sample * osc->amp;
}

void generate_sound(int duration, int num_oscillators, Oscillator oscs[]) {
    FILE* fp = fopen("sound.raw", "wb");
    if (fp == NULL) {
        printf("Error: could not open file.\n");
        exit(1);
    }

    float max_amp = 0.0;
    for (int i = 0; i < num_oscillators; i++) {
        if (oscs[i].amp > max_amp) {
            max_amp = oscs[i].amp;
        }
    }

    for (int i = 0; i < duration * SAMPLE_RATE; i++) {
        float sum = 0.0;
        for (int j = 0; j < num_oscillators; j++) {
            sum += oscillate(&oscs[j]);
        }
        float scaled_sum = sum / max_amp;
        fwrite(&scaled_sum, sizeof(float), 1, fp);
    }

    fclose(fp);
}

int main() {
    int duration = 10; // in seconds
    int num_oscillators = 2;

    Oscillator oscs[num_oscillators];
    init_oscillator(&oscs[0], 440.0, 0.5); // A4 note
    init_oscillator(&oscs[1], 880.0, 0.25); // A5 note

    generate_sound(duration, num_oscillators, oscs);

    printf("Sound generated successfully!\n");
    return 0;
}