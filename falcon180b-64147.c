//Falcon-180B DATASET v1.0 Category: Audio processing ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SAMPLE_RATE 44100
#define TWO_PI 6.283185307179586

typedef struct {
    int freq;
    int amp;
} tone_t;

void generate_tone(tone_t* tone, double* buffer, int buffer_size) {
    double phase = 0;
    for (int i = 0; i < buffer_size; i++) {
        double sample = sin(phase) * tone->amp;
        buffer[i] += sample;
        phase += TWO_PI * tone->freq / SAMPLE_RATE;
    }
}

int main() {
    // Initialize tones
    tone_t tone1 = {440, 5000};
    tone_t tone2 = {880, 5000};

    // Allocate memory for audio buffer
    double* buffer = malloc(SAMPLE_RATE * sizeof(double));
    if (buffer == NULL) {
        printf("Error: Could not allocate memory for audio buffer.\n");
        return 1;
    }

    // Generate audio
    int buffer_size = SAMPLE_RATE;
    generate_tone(&tone1, buffer, buffer_size);
    generate_tone(&tone2, buffer, buffer_size);

    // Save audio to file
    FILE* fp = fopen("romeo_and_juliet.wav", "wb");
    if (fp == NULL) {
        printf("Error: Could not open file for writing.\n");
        free(buffer);
        return 1;
    }

    fwrite(buffer, sizeof(double), buffer_size, fp);

    fclose(fp);
    free(buffer);

    return 0;
}