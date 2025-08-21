//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define PI 3.14159265358979323846
#define N 1024
#define Fs 44100
#define BLOCK_SIZE 256
#define OVERLAP_SIZE 128

typedef struct {
    float *data;
    int size;
} Signal;

typedef struct {
    float *data;
    int size;
    int pos;
} Buffer;

Signal *signal;
Buffer *buffer;

void init_signal(void) {
    signal = (Signal*)malloc(sizeof(Signal));
    signal->data = (float*)malloc(N * sizeof(float));
    signal->size = N;
    for (int i = 0; i < N; i++) {
        signal->data[i] = sin(2 * PI * 440 * i / Fs);
    }
}

void init_buffer(void) {
    buffer = (Buffer*)malloc(sizeof(Buffer));
    buffer->data = (float*)malloc(BLOCK_SIZE * sizeof(float));
    buffer->size = BLOCK_SIZE;
    buffer->pos = 0;
}

void write_buffer(float *data, int size) {
    for (int i = 0; i < size; i++) {
        buffer->data[buffer->pos] = data[i];
        buffer->pos++;
        if (buffer->pos == BLOCK_SIZE) {
            buffer->pos = 0;
        }
    }
}

void process_buffer(void) {
    for (int i = 0; i < BLOCK_SIZE; i++) {
        float sum = 0;
        for (int j = 0; j < N; j++) {
            sum += signal->data[j] * buffer->data[(i - j + BLOCK_SIZE) % BLOCK_SIZE];
        }
        buffer->data[i] = sum;
    }
}

void overlap_add(void) {
    for (int i = 0; i < BLOCK_SIZE - OVERLAP_SIZE; i++) {
        signal->data[i] += buffer->data[i];
    }
    for (int i = BLOCK_SIZE - OVERLAP_SIZE; i < N; i++) {
        signal->data[i] += buffer->data[(i - BLOCK_SIZE + N) % N];
    }
}

int main(void) {
    init_signal();
    init_buffer();
    while (1) {
        write_buffer(signal->data, N);
        process_buffer();
        overlap_add();
    }
    return 0;
}