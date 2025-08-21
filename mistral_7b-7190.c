//MISTRAL-7B DATASET v1.0 Category: Digital signal processing ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SAMPLE_RATE 1000.0
#define NUM_SAMPLES 1000
#define WINDOW_SIZE 25

typedef struct {
    float data[NUM_SAMPLES];
    float mean;
    float variance;
} Signal;

void process_signal(Signal* signal) {
    int i, j;
    float sum = 0.0, sum_squares = 0.0;

    // Calculate mean and variance using windowed method
    for (i = 0; i < NUM_SAMPLES; i += WINDOW_SIZE) {
        for (j = i; j < i + WINDOW_SIZE && j < NUM_SAMPLES; j++) {
            sum += signal->data[j];
            sum_squares += pow(signal->data[j], 2.0);
        }

        signal->mean += sum / WINDOW_SIZE;
        signal->variance += (sum_squares / WINDOW_SIZE) - pow(signal->mean, 2.0);
    }

    signal->mean /= NUM_SAMPLES / WINDOW_SIZE;
    signal->variance /= NUM_SAMPLES / WINDOW_SIZE;
}

int main(void) {
    int i;
    float input[NUM_SAMPLES];
    Signal signal = {0};

    // Generate post-apocalyptic noise signal
    for (i = 0; i < NUM_SAMPLES; i++) {
        input[i] = rand() % 255 / 127.0 * 10.0; // Generate random values between -10 and 10
        if (rand() % 10 == 0) input[i] += (float)rand() / RAND_MAX * 20.0; // Add occasional large spikes
    }

    // Process the signal
    process_signal(&signal);

    printf("Mean: %.2f\n", signal.mean);
    printf("Variance: %.2f\n", signal.variance);

    // Clean up and exit
    free(input);
    return 0;
}