//GPT-4o-mini DATASET v1.0 Category: Digital signal processing ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define SAMPLE_RATE 44100
#define NUM_SAMPLES 2048
#define FILTER_ORDER 5

// Function to generate white noise
void generate_noise(float *noise, size_t num_samples) {
    for (size_t i = 0; i < num_samples; i++) {
        noise[i] = (float)(rand() % 2000 - 1000) / 1000.0f;  // Normalizing noise
    }
}

// Function to apply the FIR filter
void fir_filter(float *input, float *output, float *coefficients, size_t num_samples) {
    for (size_t n = 0; n < num_samples; n++) {
        output[n] = 0.0f; // Initialize output sample
        for (size_t k = 0; k < FILTER_ORDER; k++) {
            if (n >= k) {
                output[n] += coefficients[k] * input[n - k];
            }
        }
    }
}

// Function to visualize the output
void visualize_output(float *signal, size_t num_samples) {
    for (size_t i = 0; i < num_samples; i++) {
        int magnitude = (int)(signal[i] * 40);  // Scale for visualization
        if (magnitude > 40) magnitude = 40;      // Cap to max width
        if (magnitude < -40) magnitude = -40;    // Cap to min width
        printf("%3d | ", i);
        for (int j = -40; j < magnitude; j++) {
            printf("*");
        }
        printf("\n");
    }
}

int main() {
    srand((unsigned int)time(NULL));  // Seed for random generation

    // Step 1: Generate white noise
    float noise[NUM_SAMPLES];
    generate_noise(noise, NUM_SAMPLES);
    
    // Step 2: Define filter coefficients (simple averaging filter)
    float coefficients[FILTER_ORDER] = {0.2f, 0.2f, 0.2f, 0.2f, 0.2f};  // Average of 5 samples

    // Step 3: Filtered output array
    float filtered_output[NUM_SAMPLES];

    // Step 4: Apply the FIR filter
    fir_filter(noise, filtered_output, coefficients, NUM_SAMPLES);

    // Step 5: Visualize the original noise and filtered output
    printf("Original White Noise Signal:\n");
    visualize_output(noise, NUM_SAMPLES);
    
    printf("\nFiltered Output Signal:\n");
    visualize_output(filtered_output, NUM_SAMPLES);

    return 0;
}