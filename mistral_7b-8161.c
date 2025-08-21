//MISTRAL-7B DATASET v1.0 Category: Digital signal processing ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>

#define N 128
#define FILTER_LENGTH 11

/* Function to compute moving average filter */
void moving_average(float signal[], float filter[], float output[], int length, int filter_length) {
    int i, j;
    float sum;

    for (i = 0; i < length - filter_length + 1; i++) {
        sum = 0.0;
        for (j = 0; j < filter_length; j++) {
            sum += signal[i+j] * filter[j];
        }
        output[i] = sum;
    }
}

int main() {
    float input[N], filter[FILTER_LENGTH], output[N];

    /* Generate random input signal */
    srand(time(NULL));
    for (int i = 0; i < N; i++) {
        input[i] = (float) rand() / RAND_MAX;
    }

    /* Initialize moving average filter coefficients */
    float sum = 0.0;
    for (int i = 0; i < FILTER_LENGTH; i++) {
        filter[i] = 1.0 / FILTER_LENGTH;
        sum += filter[i];
    }

    for (int i = 0; i < FILTER_LENGTH; i++) {
        filter[i] /= sum;
    }

    /* Apply moving average filter */
    moving_average(input, filter, output, N, N);

    /* Print filtered signal to console */
    printf("Filtered signal:\n");
    for (int i = 0; i < N; i++) {
        printf("%.4f\n", output[i]);
    }

    return 0;
}