//MISTRAL-7B DATASET v1.0 Category: Time Travel Simulator ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define BUFFER_SIZE 10

typedef struct {
    double values[BUFFER_SIZE];
    int head;
    int tail;
} CircularBuffer;

void init_buffer(CircularBuffer *cb) {
    cb->head = 0;
    cb->tail = 0;
}

void push(CircularBuffer *cb, double value) {
    cb->values[cb->head] = value;
    cb->head = (cb->head + 1) % BUFFER_SIZE;

    if ((cb->tail + 1) % BUFFER_SIZE == cb->head) {
        cb->tail = (cb->tail + 1) % BUFFER_SIZE;
    }
}

double pop(CircularBuffer *cb) {
    double value = cb->values[cb->tail];
    cb->tail = (cb->tail + 1) % BUFFER_SIZE;
    return value;
}

void print_buffer(CircularBuffer cb) {
    int i;
    for (i = cb.tail; i != cb.head; i = (i + 1) % BUFFER_SIZE) {
        printf("%.2f ", cb.values[i]);
    }
    printf("\b\b-> ");
    printf("%.2f\n", cb.values[cb.head]);
}

int main() {
    CircularBuffer x_buffer;
    init_buffer(&x_buffer);
    double x = 0.0;
    int time_travel_steps = 10;

    srand(time(NULL));

    printf("Current time: %.2f\n", x);

    for (int i = 0; i < BUFFER_SIZE + time_travel_steps; i++) {
        double next_x = x + (rand() / (double)RAND_MAX) * 0.1;
        push(&x_buffer, next_x);
        x = next_x;

        if (i >= BUFFER_SIZE) {
            double prev_x = pop(&x_buffer);
            printf("Prev time: %.2f\n", prev_x);
            printf("Current time: %.2f\n", x);
            fflush(stdout);
            usleep(100000); // Simulate some time passing
        }
    }

    printf("Time travel completed.\n");

    print_buffer(x_buffer);

    return 0;
}