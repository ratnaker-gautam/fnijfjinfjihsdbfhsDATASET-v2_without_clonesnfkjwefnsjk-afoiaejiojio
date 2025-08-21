//MISTRAL-7B DATASET v1.0 Category: Digital signal processing ; Style: asynchronous
#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <pthread.h>

#define FILTER_LENGTH 10
#define PI 3.14159265358979323846

typedef struct {
    float input[FILTER_LENGTH];
    float output;
    int head;
    int tail;
} CircularBuffer;

typedef struct {
    CircularBuffer filter_input;
    CircularBuffer filter_output;
    pthread_mutex_t mutex;
} Filter;

void filter_init(Filter *filter) {
    pthread_mutex_init(&filter->mutex, NULL);
    memset(&filter->filter_input, 0, sizeof(CircularBuffer));
    memset(&filter->filter_output, 0, sizeof(CircularBuffer));
}

void filter_input(Filter *filter, float sample) {
    pthread_mutex_lock(&filter->mutex);

    filter->filter_input.input[filter->filter_input.head] = sample;
    filter->filter_input.head = (filter->filter_input.head + 1) % FILTER_LENGTH;

    process_filter(filter);

    pthread_mutex_unlock(&filter->mutex);
}

void process_filter(Filter *filter) {
    float sum = 0.0;
    int i;

    CircularBuffer *filter_input = &filter->filter_input;
    CircularBuffer *filter_output = &filter->filter_output;

    filter_output->head = filter_input->head;
    filter_output->tail = filter_output->tail;

    for (i = filter_output->head; i != filter_input->head; i = (i + 1) % FILTER_LENGTH) {
        sum += filter_input->input[i] * (0.5 - sin(2 * PI * i / FILTER_LENGTH));
    }

    filter_output->output = sum;
}

int main() {
    Filter filter;
    Filter *filter_ptr = &filter;
    filter_init(filter_ptr);

    int i;
    for (i = 0; i < 100; i++) {
        filter_input(filter_ptr, (float) i / 10.0);
    }

    printf("Filter output: %f\n", filter_ptr->filter_output.output);

    return 0;
}