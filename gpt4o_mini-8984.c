//GPT-4o-mini DATASET v1.0 Category: Digital signal processing ; Style: recursive
#include <stdio.h>
#include <stdlib.h>

#define SIGNAL_LENGTH 10
#define ALPHA 0.1 // Low-pass filter coefficient

// Recursive function to apply low-pass filter
void low_pass_filter(double *input, double *output, int index) {
    if (index == 0) {
        // The base case, the first output is the same as the first input
        output[0] = input[0];
    } else {
        // Recursive case: Apply the filter formula
        output[index] = ALPHA * input[index] + (1 - ALPHA) * output[index - 1];
    }

    // Call the function recursively for the next sample
    if (index < SIGNAL_LENGTH - 1) {
        low_pass_filter(input, output, index + 1);
    }
}

int main() {
    double input_signal[SIGNAL_LENGTH] = {1.0, 2.0, 3.0, 4.0, 3.5, 2.5, 1.5, 0.5, 0.0, -1.0};
    double filtered_signal[SIGNAL_LENGTH];

    // Call the recursive low-pass filter function
    low_pass_filter(input_signal, filtered_signal, 0);

    // Output the original and filtered signals
    printf("Original Signal: [");
    for (int i = 0; i < SIGNAL_LENGTH; i++) {
        printf("%f", input_signal[i]);
        if (i < SIGNAL_LENGTH - 1) {
            printf(", ");
        }
    }
    printf("]\n");

    printf("Filtered Signal: [");
    for (int i = 0; i < SIGNAL_LENGTH; i++) {
        printf("%f", filtered_signal[i]);
        if (i < SIGNAL_LENGTH - 1) {
            printf(", ");
        }
    }
    printf("]\n");

    return 0;
}