//GEMINI-pro DATASET v1.0 Category: Audio processing ; Style: thoughtful
#include <portaudio.h>
#include <stdio.h>
#include <stdlib.h>

// Define the sample rate and number of channels
#define SAMPLE_RATE 44100
#define NUM_CHANNELS 2

// Define the buffer size
#define BUFFER_SIZE 1024

// Define the callback function that will be called by PortAudio to process audio
static int callback(const void *inputBuffer, void *outputBuffer,
                    unsigned long framesPerBuffer, const PaStreamCallbackTimeInfo *timeInfo,
                    PaStreamCallbackFlags statusFlags, void *userData) {
  // Cast the input and output buffers to float pointers
  const float *input = (const float *)inputBuffer;
  float *output = (float *)outputBuffer;

  // Process the audio data
  for (unsigned int i = 0; i < framesPerBuffer; i++) {
    // Get the input sample
    float inputSample = input[i * NUM_CHANNELS];

    // Apply a simple delay effect
    float delayedSample = inputSample * 0.5f;

    // Output the delayed sample
    output[i * NUM_CHANNELS] = delayedSample;
    output[i * NUM_CHANNELS + 1] = delayedSample;
  }

  // Return paContinue to indicate that the stream should continue playing
  return paContinue;
}

// Main function
int main(int argc, char *argv[]) {
  // Initialize PortAudio
  PaError err = Pa_Initialize();
  if (err != paNoError) {
    fprintf(stderr, "Error initializing PortAudio: %s\n", Pa_GetErrorText(err));
    return EXIT_FAILURE;
  }

  // Open a stream for playback
  PaStream *stream;
  err = Pa_OpenDefaultStream(&stream, NUM_CHANNELS, NUM_CHANNELS, paFloat32, SAMPLE_RATE, BUFFER_SIZE, callback, NULL);
  if (err != paNoError) {
    fprintf(stderr, "Error opening stream: %s\n", Pa_GetErrorText(err));
    Pa_Terminate();
    return EXIT_FAILURE;
  }

  // Start the stream
  err = Pa_StartStream(stream);
  if (err != paNoError) {
    fprintf(stderr, "Error starting stream: %s\n", Pa_GetErrorText(err));
    Pa_CloseStream(stream);
    Pa_Terminate();
    return EXIT_FAILURE;
  }

  // Wait for the user to press Enter
  printf("Press Enter to stop the stream...\n");
  getchar();

  // Stop the stream
  err = Pa_StopStream(stream);
  if (err != paNoError) {
    fprintf(stderr, "Error stopping stream: %s\n", Pa_GetErrorText(err));
    Pa_CloseStream(stream);
    Pa_Terminate();
    return EXIT_FAILURE;
  }

  // Close the stream
  err = Pa_CloseStream(stream);
  if (err != paNoError) {
    fprintf(stderr, "Error closing stream: %s\n", Pa_GetErrorText(err));
    Pa_Terminate();
    return EXIT_FAILURE;
  }

  // Terminate PortAudio
  Pa_Terminate();

  return EXIT_SUCCESS;
}