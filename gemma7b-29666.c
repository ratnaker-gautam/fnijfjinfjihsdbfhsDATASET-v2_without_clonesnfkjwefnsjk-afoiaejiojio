//Gemma-7B DATASET v1.0 Category: Digital signal processing ; Style: retro
#include <stdio.h>
#include <math.h>

#define SAMPLE_RATE 44100
#define BUFFER_SIZE 2048

typedef struct {
    short int samples[BUFFER_SIZE];
    int head, tail;
} SampleBuffer;

SampleBuffer sb;

void initialiseSampleBuffer() {
    sb.head = 0;
    sb.tail = -1;
    for (int i = 0; i < BUFFER_SIZE; i++) {
        sb.samples[i] = 0;
    }
}

void addToSampleBuffer(short int sample) {
    sb.samples[sb.tail] = sample;
    sb.tail++;

    if (sb.tail == BUFFER_SIZE - 1) {
        sb.head = (sb.head + 1) % BUFFER_SIZE;
    }
}

short int readFromSampleBuffer() {
    short int sample = sb.samples[sb.head];
    sb.head++;

    if (sb.head == sb.tail) {
        initialiseSampleBuffer();
    }

    return sample;
}

int main() {
    initialiseSampleBuffer();

    short int frequency = 1000;
    short int amplitude = 128;

    for (int i = 0; i < 1000; i++) {
        addToSampleBuffer(amplitude * sin(2 * M_PI * frequency * i / SAMPLE_RATE));
    }

    for (int i = 0; i < 1000; i++) {
        short int sample = readFromSampleBuffer();
        printf("%hi ", sample);
    }

    return 0;
}