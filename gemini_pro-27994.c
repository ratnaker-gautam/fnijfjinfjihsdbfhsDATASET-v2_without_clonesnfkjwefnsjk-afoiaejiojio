//GEMINI-pro DATASET v1.0 Category: Audio processing ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <portaudio.h>

#define NUM_CHANNELS 2
#define SAMPLE_RATE 44100
#define FRAMES_PER_BUFFER 512
#define NUM_SECONDS 10

typedef struct {
  float left_phase;
  float right_phase;
} stereo_phase_t;

typedef struct {
  stereo_phase_t phase;
  float frequency;
  float amplitude;
} oscillator_t;

oscillator_t *create_oscillator(float frequency, float amplitude) {
  oscillator_t *osc = malloc(sizeof(oscillator_t));
  osc->phase.left_phase = 0.0f;
  osc->phase.right_phase = 0.0f;
  osc->frequency = frequency;
  osc->amplitude = amplitude;
  return osc;
}

void destroy_oscillator(oscillator_t *osc) {
  free(osc);
}

int main(int argc, char *argv[]) {
  // Initialize PortAudio
  PaError err = Pa_Initialize();
  if (err != paNoError) {
    fprintf(stderr, "Error initializing PortAudio: %s\n", Pa_GetErrorText(err));
    return EXIT_FAILURE;
  }

  // Open an audio stream
  PaStream *stream;
  err = Pa_OpenDefaultStream(&stream, NUM_CHANNELS, 0, paFloat32, SAMPLE_RATE, FRAMES_PER_BUFFER, NULL, NULL);
  if (err != paNoError) {
    fprintf(stderr, "Error opening audio stream: %s\n", Pa_GetErrorText(err));
    return EXIT_FAILURE;
  }

  // Start the stream
  err = Pa_StartStream(stream);
  if (err != paNoError) {
    fprintf(stderr, "Error starting audio stream: %s\n", Pa_GetErrorText(err));
    return EXIT_FAILURE;
  }

  // Create an array of oscillators
  oscillator_t *oscillators[3];
  oscillators[0] = create_oscillator(440.0f, 0.5f);
  oscillators[1] = create_oscillator(880.0f, 0.25f);
  oscillators[2] = create_oscillator(1320.0f, 0.125f);

  // Generate audio data
  float *buffer = malloc(FRAMES_PER_BUFFER * NUM_CHANNELS * sizeof(float));
  for (int i = 0; i < NUM_SECONDS * SAMPLE_RATE / FRAMES_PER_BUFFER; i++) {
    // Generate samples for each oscillator
    for (int j = 0; j < 3; j++) {
      oscillator_t *osc = oscillators[j];
      for (int k = 0; k < FRAMES_PER_BUFFER; k++) {
        // Calculate the phase increment
        float phase_increment = osc->frequency * 2 * M_PI / SAMPLE_RATE;

        // Update the phase
        osc->phase.left_phase += phase_increment;
        osc->phase.right_phase += phase_increment;

        // Calculate the sample value
        float sample = osc->amplitude * sinf(osc->phase.left_phase);
        buffer[k * NUM_CHANNELS + j] = sample;
        buffer[k * NUM_CHANNELS + j + 1] = sample;
      }
    }

    // Write the samples to the audio stream
    err = Pa_WriteStream(stream, buffer, FRAMES_PER_BUFFER);
    if (err != paNoError) {
      fprintf(stderr, "Error writing to audio stream: %s\n", Pa_GetErrorText(err));
      break;
    }
  }

  // Stop the stream
  err = Pa_StopStream(stream);
  if (err != paNoError) {
    fprintf(stderr, "Error stopping audio stream: %s\n", Pa_GetErrorText(err));
  }

  // Close the stream
  err = Pa_CloseStream(stream);
  if (err != paNoError) {
    fprintf(stderr, "Error closing audio stream: %s\n", Pa_GetErrorText(err));
  }

  // Terminate PortAudio
  err = Pa_Terminate();
  if (err != paNoError) {
    fprintf(stderr, "Error terminating PortAudio: %s\n", Pa_GetErrorText(err));
  }

  // Destroy the oscillators
  for (int i = 0; i < 3; i++) {
    destroy_oscillator(oscillators[i]);
  }

  // Free the buffer
  free(buffer);

  return EXIT_SUCCESS;
}