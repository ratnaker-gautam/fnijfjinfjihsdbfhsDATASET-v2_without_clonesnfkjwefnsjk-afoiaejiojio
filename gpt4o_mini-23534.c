//GPT-4o-mini DATASET v1.0 Category: Digital signal processing ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SAMPLE_RATE 44100
#define PI 3.14159265358979323846
#define MAX_FREQUENCY 22050
#define BUFFER_SIZE 512

// Function prototypes
void generate_sine_wave(double frequency, double amplitude, double duration, double* buffer);
void apply_fade_in(double* buffer, int size, double fade_time);
void apply_fade_out(double* buffer, int size, double fade_time);
void print_buffer(double* buffer, int size);

int main() {
    double frequency = 440.0;  // A4 frequency in Hz
    double amplitude = 0.5;     // Amplitude (0.0 to 1.0)
    double duration = 5.0;      // Duration in seconds
    double fade_in_time = 1.0; // Fade-in time in seconds
    double fade_out_time = 1.0; // Fade-out time in seconds
    
    // Allocate buffer for the audio signal
    int buffer_size = (int)(SAMPLE_RATE * duration);
    double* buffer = (double*)malloc(buffer_size * sizeof(double));
    if (!buffer) {
        fprintf(stderr, "Memory allocation failed\n");
        return 1;
    }

    // Generate sine wave
    generate_sine_wave(frequency, amplitude, duration, buffer);
    
    // Apply fade-in effect
    apply_fade_in(buffer, buffer_size, fade_in_time);
    
    // Apply fade-out effect
    apply_fade_out(buffer, buffer_size, fade_out_time);
    
    // Print the generated audio buffer
    print_buffer(buffer, buffer_size);
    
    // Clean up
    free(buffer);
    return 0;
}

// Function to generate a sine wave
void generate_sine_wave(double frequency, double amplitude, double duration, double* buffer) {
    int samples = (int)(SAMPLE_RATE * duration);
    for (int i = 0; i < samples; ++i) {
        buffer[i] = amplitude * sin((2 * PI * frequency * i) / SAMPLE_RATE);
    }
}

// Function to apply a fade-in effect
void apply_fade_in(double* buffer, int size, double fade_time) {
    int fade_samples = (int)(SAMPLE_RATE * fade_time);
    for (int i = 0; i < fade_samples && i < size; ++i) {
        buffer[i] *= (double)i / fade_samples;
    }
}

// Function to apply a fade-out effect
void apply_fade_out(double* buffer, int size, double fade_time) {
    int fade_samples = (int)(SAMPLE_RATE * fade_time);
    for (int i = 0; i < fade_samples && (size - 1 - i) >= 0; ++i) {
        buffer[size - 1 - i] *= (double)i / fade_samples;
    }
}

// Function to print the buffer values for inspection
void print_buffer(double* buffer, int size) {
    for (int i = 0; i < size; ++i) {
        printf("%.4f\n", buffer[i]);
    }
}