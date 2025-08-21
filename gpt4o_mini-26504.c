//GPT-4o-mini DATASET v1.0 Category: Digital signal processing ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>

#define SAMPLE_SIZE 1024
#define FILTER_SIZE 5

void print_array(double *array, int size) {
    for (int i = 0; i < size; i++) {
        printf("%.2f ", array[i]);
    }
    printf("\n");
}

void apply_moving_average_filter(double *input, double *output, int size, int filter_size) {
    for (int i = 0; i < size; i++) {
        double sum = 0.0;
        int count = 0;

        for (int j = -filter_size / 2; j <= filter_size / 2; j++) {
            if (i + j >= 0 && i + j < size) {
                sum += input[i + j];
                count++;
            }
        }
        output[i] = sum / count;  // Average the summation
    }
}

int main() {
    double signal[SAMPLE_SIZE];
    double filtered_signal[SAMPLE_SIZE];

    // Generating a cheerful signal (sine wave)
    for (int i = 0; i < SAMPLE_SIZE; i++) {
        signal[i] = 0.5 * sin(2 * 3.14159 * (i / 100.0)) + 0.5; // Sine wave signal
    }

    printf("Original Signal Samples:\n");
    print_array(signal, SAMPLE_SIZE);
    
    // Apply moving average filter
    apply_moving_average_filter(signal, filtered_signal, SAMPLE_SIZE, FILTER_SIZE);

    printf("\nFiltered Signal Samples:\n");
    print_array(filtered_signal, SAMPLE_SIZE);

    // Comparing original and filtered signals
    printf("\nComparison of Original and Filtered Signals:\n");
    for (int i = 0; i < SAMPLE_SIZE; i++) {
        printf("Original: %.2f | Filtered: %.2f\n", signal[i], filtered_signal[i]);
    }

    return 0;
}