//GEMINI-pro DATASET v1.0 Category: Audio processing ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <portaudio.h>

#define SAMPLE_RATE 44100
#define FRAMES_PER_BUFFER 1024
#define NUM_CHANNELS 2

// Callback function for PortAudio
static int callback(const void *input, void *output, unsigned long frameCount, const PaStreamCallbackTimeInfo *timeInfo, PaStreamCallbackFlags statusFlags, void *userData)
{
  // Get the input buffer
  const float *in = (const float *)input;

  // Get the output buffer
  float *out = (float *)output;

  // Process the audio data
  for (unsigned int i = 0; i < frameCount * NUM_CHANNELS; i++)
  {
    // Apply a simple delay effect
    out[i] = in[i] * 0.5 + out[i] * 0.5;
  }

  // Return 0 to indicate successful processing
  return 0;
}

int main(int argc, char *argv[])
{
  // Initialize PortAudio
  PaError err = Pa_Initialize();
  if (err != paNoError)
  {
    fprintf(stderr, "Error initializing PortAudio: %s\n", Pa_GetErrorText(err));
    return EXIT_FAILURE;
  }

  // Open the default audio input and output devices
  PaStream *stream;
  err = Pa_OpenDefaultStream(&stream, NUM_CHANNELS, NUM_CHANNELS, paFloat32, SAMPLE_RATE, FRAMES_PER_BUFFER, callback, NULL);
  if (err != paNoError)
  {
    fprintf(stderr, "Error opening default audio stream: %s\n", Pa_GetErrorText(err));
    Pa_Terminate();
    return EXIT_FAILURE;
  }

  // Start the audio stream
  err = Pa_StartStream(stream);
  if (err != paNoError)
  {
    fprintf(stderr, "Error starting audio stream: %s\n", Pa_GetErrorText(err));
    Pa_CloseStream(stream);
    Pa_Terminate();
    return EXIT_FAILURE;
  }

  // Keep the audio stream running for 5 seconds
  Pa_Sleep(5000);

  // Stop the audio stream
  err = Pa_StopStream(stream);
  if (err != paNoError)
  {
    fprintf(stderr, "Error stopping audio stream: %s\n", Pa_GetErrorText(err));
    Pa_CloseStream(stream);
    Pa_Terminate();
    return EXIT_FAILURE;
  }

  // Close the audio stream
  err = Pa_CloseStream(stream);
  if (err != paNoError)
  {
    fprintf(stderr, "Error closing audio stream: %s\n", Pa_GetErrorText(err));
    Pa_Terminate();
    return EXIT_FAILURE;
  }

  // Terminate PortAudio
  Pa_Terminate();

  return EXIT_SUCCESS;
}