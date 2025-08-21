//Falcon2-11B DATASET v1.0 Category: Audio processing ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SAMPLE_RATE 44100
#define BUFFER_SIZE 4096

int main() {
    FILE *input_file, *output_file;
    int sample, i;
    int16_t buffer[BUFFER_SIZE];
    int16_t *input_buffer, *output_buffer;
    float amplitude;

    input_file = fopen("input.wav", "r");
    if (input_file == NULL) {
        fprintf(stderr, "Error opening input file\n");
        exit(1);
    }

    output_file = fopen("output.wav", "w");
    if (output_file == NULL) {
        fprintf(stderr, "Error opening output file\n");
        exit(1);
    }

    input_buffer = (int16_t *)malloc(sizeof(int16_t) * SAMPLE_RATE * 2);
    if (input_buffer == NULL) {
        fprintf(stderr, "Error allocating memory for input buffer\n");
        exit(1);
    }

    output_buffer = (int16_t *)malloc(sizeof(int16_t) * SAMPLE_RATE * 2);
    if (output_buffer == NULL) {
        fprintf(stderr, "Error allocating memory for output buffer\n");
        exit(1);
    }

    fread(input_buffer, sizeof(int16_t), SAMPLE_RATE * 2, input_file);
    fclose(input_file);

    for (i = 0; i < SAMPLE_RATE * 2; i++) {
        buffer[i] = input_buffer[i];
    }

    amplitude = 0.5;
    for (i = 0; i < SAMPLE_RATE * 2; i++) {
        buffer[i] *= amplitude;
    }

    fwrite(buffer, sizeof(int16_t), SAMPLE_RATE * 2, output_file);
    fclose(output_file);

    free(input_buffer);
    free(output_buffer);

    return 0;
}