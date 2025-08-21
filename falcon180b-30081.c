//Falcon-180B DATASET v1.0 Category: Audio processing ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define SAMPLE_RATE 44100
#define AUDIO_BUFFER_SIZE 1024
#define NUM_CHANNELS 2

typedef struct {
    int16_t *data;
    int length;
} AudioBuffer;

void generateSineWave(int16_t *buffer, int length) {
    int i;
    for (i = 0; i < length; i++) {
        buffer[i] = (int) (32767 * sin(2 * M_PI * i / SAMPLE_RATE));
    }
}

void generateNoise(int16_t *buffer, int length) {
    int i;
    for (i = 0; i < length; i++) {
        buffer[i] = rand() % 32768 - 16384;
    }
}

void mixAudioBuffers(AudioBuffer *buffer1, AudioBuffer *buffer2, AudioBuffer *outputBuffer) {
    int i, j;
    for (i = 0, j = 0; i < buffer1->length; i++, j++) {
        outputBuffer->data[j] = buffer1->data[i] + buffer2->data[i];
    }
}

int main() {
    AudioBuffer buffer1, buffer2, outputBuffer;
    buffer1.data = (int16_t *) malloc(AUDIO_BUFFER_SIZE * NUM_CHANNELS * sizeof(int16_t));
    buffer2.data = (int16_t *) malloc(AUDIO_BUFFER_SIZE * NUM_CHANNELS * sizeof(int16_t));
    outputBuffer.data = (int16_t *) malloc(AUDIO_BUFFER_SIZE * NUM_CHANNELS * sizeof(int16_t));

    generateSineWave(buffer1.data, AUDIO_BUFFER_SIZE);
    generateNoise(buffer2.data, AUDIO_BUFFER_SIZE);

    mixAudioBuffers(&buffer1, &buffer2, &outputBuffer);

    FILE *outputFile;
    outputFile = fopen("output.raw", "wb");
    fwrite(outputBuffer.data, sizeof(int16_t), AUDIO_BUFFER_SIZE * NUM_CHANNELS, outputFile);
    fclose(outputFile);

    free(buffer1.data);
    free(buffer2.data);
    free(outputBuffer.data);

    return 0;
}