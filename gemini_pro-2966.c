//GEMINI-pro DATASET v1.0 Category: Audio processing ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the sample rate
#define SAMPLE_RATE 44100

// Define the number of samples per second
#define SAMPLES_PER_SECOND 1000

// Define the number of seconds to play
#define SECONDS_TO_PLAY 10

// Define the size of the buffer
#define BUFFER_SIZE 1024

// Define the number of channels
#define CHANNELS 2

// Declare the buffer
float buffer[BUFFER_SIZE];

// Declare the sample counter
int sample_counter = 0;

// Declare the wave function
float wave_function(float x) {
  return sin(2 * M_PI * x);
}

// Generate a waveform
void generate_waveform() {
  // Loop through the buffer
  for (int i = 0; i < BUFFER_SIZE; i++) {
    // Calculate the sample value
    float sample = wave_function(sample_counter / (float)SAMPLES_PER_SECOND);
    // Increment the sample counter
    sample_counter++;
    // Store the sample value in the buffer
    buffer[i] = sample;
  }
}

// Play the waveform
void play_waveform() {
  // Loop through the seconds
  for (int i = 0; i < SECONDS_TO_PLAY; i++) {
    // Generate a waveform
    generate_waveform();
    // Write the waveform to the output device
    fwrite(buffer, sizeof(float), BUFFER_SIZE, stdout);
  }
}

int main() {
  // Play the waveform
  play_waveform();

  return 0;
}