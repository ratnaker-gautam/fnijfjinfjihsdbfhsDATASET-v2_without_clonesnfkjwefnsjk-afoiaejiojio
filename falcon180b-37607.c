//Falcon-180B DATASET v1.0 Category: Audio processing ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define BUFFER_SIZE 1024

typedef struct {
    int buffer[BUFFER_SIZE];
    int head;
    int tail;
    int count;
} buffer_t;

buffer_t buffer;

void init_buffer() {
    buffer.head = 0;
    buffer.tail = 0;
    buffer.count = 0;
}

void push_buffer(int value) {
    if (buffer.count == BUFFER_SIZE) {
        // buffer is full, overwrite oldest element
        buffer.head = (buffer.head + 1) % BUFFER_SIZE;
    }
    buffer.buffer[buffer.tail] = value;
    buffer.tail = (buffer.tail + 1) % BUFFER_SIZE;
    buffer.count++;
}

int pop_buffer() {
    if (buffer.count == 0) {
        // buffer is empty
        return 0;
    }
    int value = buffer.buffer[buffer.head];
    buffer.head = (buffer.head + 1) % BUFFER_SIZE;
    buffer.count--;
    return value;
}

int main() {
    init_buffer();

    // generate some audio data
    for (int i = 0; i < 44100; i++) {
        int value = sin(i / 10.0) * 32767;
        push_buffer(value);
    }

    // apply low-pass filter
    for (int i = 0; i < 44100; i++) {
        int value = pop_buffer();
        double alpha = 0.9;
        int filtered_value = (int) (alpha * value + (1 - alpha) * pop_buffer());
        push_buffer(filtered_value);
    }

    // print filtered audio data
    for (int i = 0; i < 44100; i++) {
        int value = pop_buffer();
        printf("%d\n", value);
    }

    return 0;
}