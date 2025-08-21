//GPT-4o-mini DATASET v1.0 Category: Digital signal processing ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SIGNAL_SIZE 1000
#define NOISE_LEVEL 0.2
#define FILTER_SIZE 5

// Function to generate a sine wave signal
void generate_signal(double *signal, int size, double frequency, double sample_rate) {
    for (int i = 0; i < size; i++) {
        signal[i] = sin(2.0 * M_PI * frequency * (i / sample_rate));
    }
}

// Function to add noise to the signal
void add_noise(double *signal, int size, double noise_level) {
    for (int i = 0; i < size; i++) {
        signal[i] += (rand() / (double)RAND_MAX) * 2 * noise_level - noise_level;
    }
}

// Function to apply moving average filter
void moving_average_filter(double *input_signal, double *output_signal, int size, int filter_size) {
    for (int i = 0; i < size; i++) {
        double avg = 0.0;
        int count = 0;
        
        for (int j = -filter_size; j <= filter_size; j++) {
            if (i + j >= 0 && i + j < size) {
                avg += input_signal[i + j];
                count++;
            }
        }
        output_signal[i] = avg / count;
    }
}

// Function to print the signals
void print_signals(double *original, double *filtered, int size) {
    printf("Index\tOriginal\tFiltered\n");
    for (int i = 0; i < size; i++) {
        printf("%d\t%.4f\t%.4f\n", i, original[i], filtered[i]);
    }
}

int main() {
    srand(time(NULL));
    
    double signal[SIGNAL_SIZE];
    double noisy_signal[SIGNAL_SIZE];
    double filtered_signal[SIGNAL_SIZE];

    double frequency = 5.0;       // Frequency of the sine wave
    double sample_rate = 100.0;   // Sample rate

    // Generate the original signal
    generate_signal(signal, SIGNAL_SIZE, frequency, sample_rate);

    // Create a noisy signal
    for (int i = 0; i < SIGNAL_SIZE; i++) {
        noisy_signal[i] = signal[i];
    }
    add_noise(noisy_signal, SIGNAL_SIZE, NOISE_LEVEL);

    // Apply the low-pass filter to the noisy signal
    moving_average_filter(noisy_signal, filtered_signal, SIGNAL_SIZE, FILTER_SIZE);

    // Print the results
    print_signals(noisy_signal, filtered_signal, SIGNAL_SIZE);

    return 0;
}