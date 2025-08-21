//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define SAMPLE_RATE 44100
#define SAMPLE_SIZE 1024

typedef struct {
    int freq;
    int amp;
    int phase;
} wave_t;

void init_wave(wave_t *wave, int freq, int amp, int phase) {
    wave->freq = freq;
    wave->amp = amp;
    wave->phase = phase;
}

void generate_wave(wave_t *wave, int *out_buf, int n) {
    int i;
    int phase_incr = wave->freq * (2 * PI) / SAMPLE_RATE;
    int phase = wave->phase;
    for (i = 0; i < n; i++) {
        out_buf[i] = wave->amp * sin(phase);
        phase += phase_incr;
        if (phase >= 2 * PI) {
            phase -= 2 * PI;
        }
    }
    wave->phase = phase;
}

int main() {
    int i;
    wave_t wave1, wave2;
    int out_buf[SAMPLE_SIZE];

    // Initialize waves
    init_wave(&wave1, 440, 10000, 0);
    init_wave(&wave2, 880, 5000, 0);

    // Generate waveform
    generate_wave(&wave1, out_buf, SAMPLE_SIZE);

    // Save to file
    FILE *out_file = fopen("out.raw", "wb");
    if (out_file == NULL) {
        printf("Error: Could not open output file.\n");
        exit(1);
    }
    fwrite(out_buf, sizeof(int), SAMPLE_SIZE, out_file);
    fclose(out_file);

    return 0;
}