//Falcon-180B DATASET v1.0 Category: Audio processing ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define SAMPLE_RATE 44100
#define BUFFER_SIZE 1024
#define NUM_SECONDS 10

int main() {
    FILE *inputFile;
    FILE *outputFile;
    int16_t *buffer;
    int numSamples;
    int i;

    inputFile = fopen("input.wav", "rb");
    outputFile = fopen("output.wav", "wb");

    if (inputFile == NULL || outputFile == NULL) {
        printf("Error opening files.\n");
        exit(1);
    }

    numSamples = SAMPLE_RATE * NUM_SECONDS;
    buffer = malloc(numSamples * sizeof(int16_t));

    for (i = 0; i < numSamples; i++) {
        int16_t sample;
        fread(&sample, sizeof(int16_t), 1, inputFile);
        buffer[i] = sample;
    }

    for (i = 0; i < numSamples; i++) {
        int16_t sample = buffer[i];
        sample *= 2;
        if (sample > 32767) {
            sample = 32767;
        } else if (sample < -32768) {
            sample = -32768;
        }
        buffer[i] = sample;
    }

    fwrite(buffer, sizeof(int16_t), numSamples, outputFile);

    free(buffer);

    fclose(inputFile);
    fclose(outputFile);

    return 0;
}