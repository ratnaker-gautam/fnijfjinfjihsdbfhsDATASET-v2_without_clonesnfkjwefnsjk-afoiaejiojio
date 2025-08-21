//MISTRAL-7B DATASET v1.0 Category: Digital signal processing ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define SAMPLE_RATE 44100
#define WINDOW_SIZE 11
#define PI M_PI

typedef struct {
    float value;
    float sum;
    int index;
} moving_average_filter;

void generate_sine_wave(float* buffer, int size) {
    for (int i = 0; i < size; i++) {
        buffer[i] = sinf(2 * PI * (float)i / SAMPLE_RATE * 440);
    }
}

void moving_average(moving_average_filter* filter, float new_value) {
    filter->sum -= filter->value;
    filter->value = new_value;
    filter->sum += filter->value;
}

int main() {
    srand(time(NULL));

    int size = SAMPLE_RATE * 10;
    float* input_buffer = (float*)calloc(size, sizeof(float));
    moving_average_filter filter[WINDOW_SIZE];

    for (int i = 0; i < WINDOW_SIZE; i++) {
        filter[i].index = -1;
    }

    generate_sine_wave(input_buffer, size);

    for (int i = 0; i < size; i++) {
        if (filter[i % WINDOW_SIZE].index >= 0) {
            moving_average(&filter[i % WINDOW_SIZE], input_buffer[i]);
            printf("%.6f\n", filter[i % WINDOW_SIZE].sum / WINDOW_SIZE);
        }
        if (i >= WINDOW_SIZE && filter[i % WINDOW_SIZE].index < 0) {
            filter[i % WINDOW_SIZE].index = i;
        }
    }

    free(input_buffer);

    return 0;
}