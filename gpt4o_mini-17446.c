//GPT-4o-mini DATASET v1.0 Category: Digital signal processing ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SAMPLE_RATE 44100
#define T 5.0 // Duration of the signal in seconds
#define PI 3.14159265

// Define a structure to hold the characters
typedef struct {
    char* name;
    float* signal;
    int length;
} Character;

// Function to create a signal for a character
float* create_signal(float frequency, int length) {
    float* signal = (float*)malloc(length * sizeof(float));
    for (int i = 0; i < length; i++) {
        signal[i] = 0.5f * sin(2.0f * PI * frequency * ((float)i / SAMPLE_RATE));
    }
    return signal;
}

// Function to construct the love story through signal manipulation
void blend_signals(float* signal1, float* signal2, int length, float blend_factor) {
    for (int i = 0; i < length; i++) {
        signal1[i] = (1 - blend_factor) * signal1[i] + blend_factor * signal2[i];
    }
}

// Function to print the signal
void print_signal(float* signal, int length) {
    for (int i = 0; i < length; i++) {
        printf("%f\n", signal[i]);
    }
}

// Function to free allocated signal memory
void free_signal(float* signal) {
    free(signal);
}

// Main function - The Dance of Signals
int main() {
    // Declare the two star-crossed lovers
    Character romeo;
    romeo.name = "Romeo";
    romeo.length = (int)(T * SAMPLE_RATE);
    romeo.signal = create_signal(440.0f, romeo.length); // A4 note

    Character juliet;
    juliet.name = "Juliet";
    juliet.length = (int)(T * SAMPLE_RATE);
    juliet.signal = create_signal(493.88f, juliet.length); // B4 note

    // Blend their signals into a harmonic union
    float blend_factor = 0.5f; // Equal parts of Romeo and Juliet
    float* blended_signal = (float*)malloc(romeo.length * sizeof(float));
    for (int i = 0; i < romeo.length; i++) {
        blended_signal[i] = 0.0f;
    }
    
    // Romeo and Juliet, entwined
    blend_signals(romeo.signal, juliet.signal, romeo.length, blend_factor);

    // Print out the blended signal
    printf("The Harmonious Love Signal of %s and %s:\n", romeo.name, juliet.name);
    print_signal(blended_signal, romeo.length);

    // Free the memory allocated for their signals
    free_signal(romeo.signal);
    free_signal(juliet.signal);
    free_signal(blended_signal);

    return 0;
}