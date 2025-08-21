//Gemma-7B DATASET v1.0 Category: Digital signal processing ; Style: safe
#include <stdio.h>
#include <math.h>

#define SAMPLE_RATE 44100
#define BUFFER_SIZE 1024

typedef struct {
    short samples[BUFFER_SIZE];
    int writeIndex;
    int readIndex;
} Buffer;

Buffer buffer;

void initializeBuffer() {
    buffer.writeIndex = 0;
    buffer.readIndex = 0;
}

void addToBuffer(short sample) {
    buffer.samples[buffer.writeIndex++] = sample;
    if (buffer.writeIndex == BUFFER_SIZE - 1) {
        buffer.writeIndex = 0;
    }
}

short readFromBuffer() {
    short sample = buffer.samples[buffer.readIndex++];
    if (buffer.readIndex == BUFFER_SIZE - 1) {
        buffer.readIndex = 0;
    }
    return sample;
}

int main() {
    initializeBuffer();

    // Generate a sine wave
    for (int i = 0; i < 1000; i++) {
        short sample = (short)(sin(i * 0.01) * 1000);
        addToBuffer(sample);
    }

    // Play the sine wave
    for (int i = 0; i < 1000; i++) {
        short sample = readFromBuffer();
        printf("%hi ", sample);
    }

    return 0;
}