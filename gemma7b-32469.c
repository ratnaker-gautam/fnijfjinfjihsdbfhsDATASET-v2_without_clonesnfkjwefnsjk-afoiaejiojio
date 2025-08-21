//Gemma-7B DATASET v1.0 Category: Digital signal processing ; Style: innovative
#include <stdio.h>
#include <math.h>

#define SAMPLE_RATE 44100
#define BUFFER_SIZE 1024

typedef struct DSP_BUFFER {
    short samples[BUFFER_SIZE];
    int head, tail;
} DSP_BUFFER;

DSP_BUFFER buffer;

void initialise_buffer() {
    buffer.head = 0;
    buffer.tail = 0;
    for (int i = 0; i < BUFFER_SIZE; i++) {
        buffer.samples[i] = 0;
    }
}

void enqueue(short sample) {
    buffer.samples[buffer.tail] = sample;
    buffer.tail++;

    if (buffer.tail == BUFFER_SIZE - 1) {
        buffer.tail = 0;
    }
}

short dequeue() {
    short sample = buffer.samples[buffer.head];
    buffer.head++;

    if (buffer.head == BUFFER_SIZE - 1) {
        buffer.head = 0;
    }

    return sample;
}

void main() {
    initialise_buffer();

    // Generate a tone
    for (int i = 0; i < 1000; i++) {
        enqueue(sin(2 * M_PI * 200 * i / SAMPLE_RATE) * 1000);
    }

    // Play the tone
    for (int i = 0; i < 1000; i++) {
        short sample = dequeue();
        printf("%hi ", sample);
    }

    printf("\n");
}