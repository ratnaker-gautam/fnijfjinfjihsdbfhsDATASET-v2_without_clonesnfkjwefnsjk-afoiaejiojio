//GPT-4o-mini DATASET v1.0 Category: Digital signal processing ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SIGNAL_LENGTH 100
#define FILTER_ORDER 5

// Function prototypes
void generate_signal(double signal[], int length);
void apply_moving_average_filter(double input[], double output[], int length, int order);
void print_signal(const char *title, double signal[], int length);

int main() {
    // Signal array to hold original and filtered signals
    double original_signal[SIGNAL_LENGTH];
    double filtered_signal[SIGNAL_LENGTH] = {0};

    // Generate a cheerful signal
    generate_signal(original_signal, SIGNAL_LENGTH);

    // Print the original signal
    print_signal("Original Signal", original_signal, SIGNAL_LENGTH);

    // Apply the moving average filter
    apply_moving_average_filter(original_signal, filtered_signal, SIGNAL_LENGTH, FILTER_ORDER);

    // Print the filtered signal
    print_signal("Filtered Signal", filtered_signal, SIGNAL_LENGTH);

    return 0;
}

// Function to generate a cheerful signal (sine wave)
void generate_signal(double signal[], int length) {
    printf("Generating a cheerful signal!\n");
    for (int i = 0; i < length; i++) {
        signal[i] = sin(2 * M_PI * i / 15.0) + 0.2 * ((rand() % 100) / 100.0 - 0.5); // Sine wave with noise
    }
}

// Function to apply a moving average filter
void apply_moving_average_filter(double input[], double output[], int length, int order) {
    printf("Applying the moving average filter!\n");
    for (int i = 0; i < length; i++) {
        double sum = 0.0;
        int count = 0;
        // Sum the last 'order' samples
        for (int j = 0; j < order; j++) {
            if (i - j >= 0) {
                sum += input[i - j];
                count++;
            }
        }
        // Calculate the average
        output[i] = sum / count;
    }
}

// Function to print a signal
void print_signal(const char *title, double signal[], int length) {
    printf("%s:\n", title);
    for (int i = 0; i < length; i++) {
        printf("%2d: %0.3f\n", i, signal[i]);
    }
    printf("\n");
}