//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

/* Define the signal parameters */
#define SAMPLE_RATE 44100
#define FREQUENCY 440
#define DURATION 5

/* Define the signal buffer size */
#define BUFFER_SIZE (SAMPLE_RATE * DURATION)

/* Generate a sine wave signal */
void generate_signal(float *buffer) {
    int i;
    float phase = 0;
    for (i = 0; i < BUFFER_SIZE; i++) {
        /* Calculate the current sample value */
        float sample = sin(2 * M_PI * FREQUENCY * phase);
        buffer[i] = sample;
        /* Update the phase for the next sample */
        phase += 2 * M_PI * FREQUENCY / SAMPLE_RATE;
    }
}

/* Apply a low-pass filter to the signal */
void filter_signal(float *buffer, float cutoff_frequency) {
    int i;
    float b = 2 * cutoff_frequency / (SAMPLE_RATE * 2);
    float a = 1 - b;
    for (i = 1; i < BUFFER_SIZE - 1; i++) {
        float y1 = buffer[i - 1] + a * buffer[i] + b * buffer[i + 1];
        buffer[i] = y1;
    }
}

/* Save the signal to a file */
void save_signal(const char *filename, float *buffer, int size) {
    FILE *file = fopen(filename, "wb");
    if (file == NULL) {
        fprintf(stderr, "Error: could not open file %s\n", filename);
        exit(1);
    }
    fwrite(buffer, sizeof(float), size, file);
    fclose(file);
}

int main() {
    float signal[BUFFER_SIZE];
    generate_signal(signal);
    filter_signal(signal, 1000);
    save_signal("signal.bin", signal, BUFFER_SIZE);
    return 0;
}