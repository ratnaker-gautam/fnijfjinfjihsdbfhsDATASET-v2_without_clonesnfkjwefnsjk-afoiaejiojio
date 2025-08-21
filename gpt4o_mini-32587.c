//GPT-4o-mini DATASET v1.0 Category: Digital signal processing ; Style: lively
#include <stdio.h>
#include <math.h>

#define SAMPLING_RATE 1000    // 1000 Hz sampling rate
#define FREQUENCY 5           // Frequency of the sine wave (5 Hz)
#define DURATION 2             // Duration of the signal in seconds
#define WINDOW_SIZE (SAMPLING_RATE * DURATION)
#define PI 3.14159265358979323846

// Function to generate a sine wave
void generate_sine_wave(double *signal, int size) {
    for (int i = 0; i < size; i++) {
        signal[i] = sin(2 * PI * FREQUENCY * (i / (double)SAMPLING_RATE));
    }
}

// Function to apply a Hamming window
void apply_hamming_window(double *signal, double *windowed_signal, int size) {
    for (int i = 0; i < size; i++) {
        double hamming_value = 0.54 - 0.46 * cos(2 * PI * i / (size - 1));
        windowed_signal[i] = signal[i] * hamming_value;
    }
}

// Function to print the signal as ASCII art
void print_signal(double *signal, int size) {
    for (int i = 0; i < size; i += 50) { // Scale down for better visualization
        int height = (int)(signal[i] * 10); // Scale signal for ASCII art
        if (height > 10) height = 10;
        if (height < -10) height = -10;
        
        for (int j = 0; j < 10; j++) {
            if (j == 10 - height) {
                printf("*"); // Place the star according to the height of the signal
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    double signal[WINDOW_SIZE];            // Array to hold the sine wave
    double windowed_signal[WINDOW_SIZE];   // Array to hold the windowed signal

    // Generate a sine wave
    generate_sine_wave(signal, WINDOW_SIZE);
    
    // Apply the Hamming window
    apply_hamming_window(signal, windowed_signal, WINDOW_SIZE);
    
    // Print the results
    printf("Original Sine Wave (with Hamming Window applied)\n");
    printf("----------------------------------------------------\n");
    
    print_signal(signal, WINDOW_SIZE);

    printf("\nWindowed Signal (Hamming)\n");
    printf("----------------------------------------------------\n");
 
    print_signal(windowed_signal, WINDOW_SIZE);

    return 0;
}