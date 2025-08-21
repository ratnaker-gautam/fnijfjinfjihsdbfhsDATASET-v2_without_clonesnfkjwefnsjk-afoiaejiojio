//GEMINI-pro DATASET v1.0 Category: Audio processing ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <math.h>

// Define some constants
#define NUM_SAMPLES 1024
#define SAMPLE_RATE 44100
#define PI 3.14159265358979323846

// Declare our audio buffer
float audio_buffer[NUM_SAMPLES];

// Function to generate a sine wave
void generate_sine_wave(float *buffer, int num_samples, float frequency, float amplitude) {
    for (int i = 0; i < num_samples; i++) {
        buffer[i] = amplitude * sin(2 * PI * frequency * i / SAMPLE_RATE);
    }
}

// Function to play the audio buffer
void play_audio(float *buffer, int num_samples) {
    // Open the audio device
    FILE *audio_device = fopen("/dev/audio", "wb");
    if (audio_device == NULL) {
        perror("Error opening audio device");
        exit(1);
    }

    // Write the audio buffer to the device
    fwrite(buffer, sizeof(float), num_samples, audio_device);

    // Close the audio device
    fclose(audio_device);
}

// Main function
int main(int argc, char *argv[]) {
    // Check if the user has specified a frequency
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <frequency>\n", argv[0]);
        exit(1);
    }

    // Parse the frequency from the command line
    float frequency = atof(argv[1]);

    // Generate a sine wave
    generate_sine_wave(audio_buffer, NUM_SAMPLES, frequency, 0.5);

    // Play the sine wave
    play_audio(audio_buffer, NUM_SAMPLES);

    return 0;
}