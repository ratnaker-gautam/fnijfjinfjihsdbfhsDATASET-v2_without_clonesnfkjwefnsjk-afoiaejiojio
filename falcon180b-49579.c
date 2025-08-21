//Falcon-180B DATASET v1.0 Category: Audio processing ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SAMPLE_RATE 44100
#define FRAME_SIZE 1024
#define NUM_FILTERS 3

typedef struct {
    float freq;
    float gain;
} Filter;

int main() {
    int i, j;
    float input[FRAME_SIZE];
    float output[FRAME_SIZE];
    Filter filters[NUM_FILTERS];

    // Initialize filters
    for (i = 0; i < NUM_FILTERS; i++) {
        filters[i].freq = i * 1000 / SAMPLE_RATE;
        filters[i].gain = 0.5;
    }

    // Generate input signal
    for (i = 0; i < FRAME_SIZE; i++) {
        input[i] = sin(2 * M_PI * i * 440 / SAMPLE_RATE);
    }

    // Apply filters
    for (i = 0; i < NUM_FILTERS; i++) {
        for (j = 0; j < FRAME_SIZE; j++) {
            output[j] += input[j] * filters[i].gain * sin(2 * M_PI * filters[i].freq * j / SAMPLE_RATE);
        }
    }

    // Write output to file
    FILE *output_file = fopen("output.raw", "wb");
    if (output_file == NULL) {
        printf("Error: could not open output file.\n");
        return 1;
    }

    fwrite(output, sizeof(float), FRAME_SIZE, output_file);

    fclose(output_file);

    return 0;
}