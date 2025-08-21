//Falcon-180B DATASET v1.0 Category: Audio processing ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SAMPLE_RATE 44100
#define BUFFER_SIZE 1024

typedef struct {
    int freq;
    int amp;
    int phase;
} SineWave;

void initSineWave(SineWave* wave, int freq, int amp, int phase) {
    wave->freq = freq;
    wave->amp = amp;
    wave->phase = phase;
}

int getSineSample(SineWave* wave) {
    return (int) (wave->amp * sin(2 * M_PI * wave->freq * (wave->phase / SAMPLE_RATE)));
}

void updateSineWave(SineWave* wave) {
    wave->phase++;
    if (wave->phase >= SAMPLE_RATE) {
        wave->phase -= SAMPLE_RATE;
    }
}

void processBuffer(int* buffer, int bufferSize, SineWave* wave) {
    for (int i = 0; i < bufferSize; i++) {
        int sample = getSineSample(wave);
        buffer[i] += sample;
    }
}

int main() {
    SineWave wave;
    initSineWave(&wave, 440, 32767, 0);

    int buffer[BUFFER_SIZE];
    for (int i = 0; i < BUFFER_SIZE; i++) {
        buffer[i] = 0;
    }

    while (1) {
        processBuffer(buffer, BUFFER_SIZE, &wave);
        for (int i = 0; i < BUFFER_SIZE; i++) {
            printf("%d ", buffer[i]);
        }
        printf("\n");
    }

    return 0;
}