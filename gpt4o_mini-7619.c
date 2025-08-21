//GPT-4o-mini DATASET v1.0 Category: Digital signal processing ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SAMPLE_RATE 44100
#define DURATION 5 // seconds
#define FREQUENCY 440 // Frequency of the sine wave

// Function to generate a sine wave
void generateSineWave(float *buffer, int sampleCount, float frequency) {
    for (int i = 0; i < sampleCount; i++) {
        buffer[i] = sinf((2.0f * M_PI * frequency * i) / SAMPLE_RATE);
    }
}

// Function to perform a simple FFT on the signal (not complete FFT, for example purposes)
void simpleFFT(float *buffer, int n) {
    // Placeholder for an actual FFT implementation
    // Here we'll just print the first 10 samples
    printf("FFT Results (first 10 samples):\n");
    for (int i = 0; i < 10 && i < n; i++) {
        printf("%f\n", buffer[i]);
    }
}

// Main function
int main() {
    int sampleCount = SAMPLE_RATE * DURATION;
    float *buffer = (float *)malloc(sampleCount * sizeof(float));
    
    if (buffer == NULL) {
        fprintf(stderr, "Memory allocation failed!\n");
        return 1;
    }
    
    // Generate a sine wave
    generateSineWave(buffer, sampleCount, FREQUENCY);
    
    // Perform a simple FFT (just a placeholder for demonstration)
    simpleFFT(buffer, sampleCount);
    
    // Save the sine wave to a file
    FILE *file = fopen("sine_wave.dat", "wb");
    if (file == NULL) {
        fprintf(stderr, "Error opening file for writing!\n");
        free(buffer);
        return 1;
    }
    
    fwrite(buffer, sizeof(float), sampleCount, file);
    fclose(file);
    
    printf("Sine wave generated and written to sine_wave.dat\n");
    
    free(buffer);
    return 0;
}