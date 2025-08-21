//Falcon-180B DATASET v1.0 Category: Audio processing ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SAMPLE_RATE 44100
#define WINDOW_SIZE 1024

typedef struct {
    int index;
    double value;
} buffer_t;

buffer_t input_buffer;
buffer_t output_buffer;

double window[WINDOW_SIZE];

void init_window() {
    for (int i = 0; i < WINDOW_SIZE; i++) {
        window[i] = (double)i / WINDOW_SIZE;
    }
}

void fill_buffer(buffer_t* buffer, double value) {
    buffer->index = (buffer->index + 1) % WINDOW_SIZE;
    buffer->value = value;
}

void process_buffer(buffer_t* input, buffer_t* output) {
    for (int i = 0; i < WINDOW_SIZE; i++) {
        double sum = 0;
        for (int j = 0; j < WINDOW_SIZE; j++) {
            int index = (i - j + WINDOW_SIZE) % WINDOW_SIZE;
            sum += input->value * window[index];
        }
        output->value = sum;
        output->index = i;
        fill_buffer(output, output->value);
    }
}

int main() {
    init_window();

    input_buffer.index = 0;
    input_buffer.value = 0;

    output_buffer.index = 0;
    output_buffer.value = 0;

    for (int i = 0; i < SAMPLE_RATE; i++) {
        double sample = sin((double)i / SAMPLE_RATE * 2 * M_PI);
        fill_buffer(&input_buffer, sample);
        process_buffer(&input_buffer, &output_buffer);
        printf("%d\n", output_buffer.index);
    }

    return 0;
}