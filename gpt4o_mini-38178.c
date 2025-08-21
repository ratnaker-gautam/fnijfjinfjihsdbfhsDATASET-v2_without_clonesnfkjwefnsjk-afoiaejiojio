//GPT-4o-mini DATASET v1.0 Category: Digital signal processing ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define SAMPLE_SIZE 100
#define WINDOW_SIZE 5

// Function to generate a random signal
void generate_signal(float *signal, int size) {
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        signal[i] = (rand() % 100) / 10.0;  // Random values between 0 and 10
    }
}

// Function to apply the moving average filter
void moving_average_filter(float *input, float *output, int size, int window_size) {
    for (int i = 0; i < size; i++) {
        float sum = 0.0;
        int count = 0;

        for (int j = -window_size / 2; j <= window_size / 2; j++) {
            if (i + j >= 0 && i + j < size) {
                sum += input[i + j];
                count++;
            }
        }
        output[i] = sum / count;  // Average the values
    }
}

// Function to print the signal data
void print_signal(const char *label, float *signal, int size) {
    printf("%s:\n", label);
    for (int i = 0; i < size; i++) {
        printf("%.2f ", signal[i]);
    }
    printf("\n");
}

int main() {
    float signal[SAMPLE_SIZE];
    float filtered_signal[SAMPLE_SIZE];

    // Generate the signal
    generate_signal(signal, SAMPLE_SIZE);
    
    // Print the original signal
    print_signal("Original Signal", signal, SAMPLE_SIZE);
    
    // Apply the moving average filter
    moving_average_filter(signal, filtered_signal, SAMPLE_SIZE, WINDOW_SIZE);
    
    // Print the filtered signal
    print_signal("Filtered Signal", filtered_signal, SAMPLE_SIZE);
    
    return 0;
}