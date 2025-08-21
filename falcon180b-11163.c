//Falcon-180B DATASET v1.0 Category: Audio processing ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SAMPLE_RATE 44100
#define SAMPLE_SIZE 2
#define BLOCK_SIZE 1024

#define PI 3.14159265358979323846

typedef struct {
    int index;
    double frequency;
    double amplitude;
    double phase;
} tone_t;

void generate_tone(tone_t *tone, double time) {
    tone->phase += tone->frequency * time * 2 * PI / SAMPLE_RATE;
    while (tone->phase >= 2 * PI) {
        tone->phase -= 2 * PI;
    }
    tone->amplitude = sin(tone->phase);
}

void mix_tones(double *buffer, int num_tones, tone_t *tones, int block_size) {
    for (int i = 0; i < block_size; i++) {
        double sum = 0;
        for (int j = 0; j < num_tones; j++) {
            sum += tones[j].amplitude * buffer[i + j * block_size];
        }
        buffer[i] = sum;
    }
}

int main() {
    int num_tones = 3;
    tone_t tones[3] = {
        {0, 440, 0.5, 0},
        {1, 660, 0.3, 0},
        {2, 880, 0.2, 0}
    };

    double buffer[BLOCK_SIZE];
    for (int i = 0; i < BLOCK_SIZE; i++) {
        buffer[i] = 0;
    }

    FILE *output_file = fopen("output.raw", "wb");
    if (output_file == NULL) {
        printf("Error: could not open output file.\n");
        return 1;
    }

    for (int i = 0; i < SAMPLE_RATE * 5; i++) {
        for (int j = 0; j < num_tones; j++) {
            generate_tone(&tones[j], i / SAMPLE_RATE);
        }
        mix_tones(buffer, num_tones, tones, BLOCK_SIZE);
        for (int k = 0; k < BLOCK_SIZE; k++) {
            fwrite(&buffer[k], SAMPLE_SIZE, 1, output_file);
        }
    }

    fclose(output_file);
    printf("Done.\n");

    return 0;
}