//GEMINI-pro DATASET v1.0 Category: Audio processing ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <portaudio.h>

#define SAMPLE_RATE 44100
#define CHANNELS 2
#define BLOCK_SIZE 512

// Callback function for PortAudio
static int callback(const void *inputBuffer, void *outputBuffer,
                    unsigned long framesPerBuffer,
                    const PaStreamCallbackTimeInfo *timeInfo,
                    PaStreamCallbackFlags statusFlags, void *userData) {
  float *in = (float *)inputBuffer;
  float *out = (float *)outputBuffer;
  (void)timeInfo; /* Prevent unused variable warnings */
  (void)statusFlags;
  (void)userData;

  // Generate a sine wave
  for (unsigned int i = 0; i < framesPerBuffer; i++) {
    float t = (float)i / SAMPLE_RATE;
    out[2 * i] = sinf(2 * M_PI * 440 * t);
    out[2 * i + 1] = out[2 * i];
  }

  // Mix in the input buffer
  for (unsigned int i = 0; i < framesPerBuffer; i++) {
    out[2 * i] += 0.5 * in[2 * i];
    out[2 * i + 1] += 0.5 * in[2 * i + 1];
  }

  return paContinue;
}

int main(int argc, char *argv[]) {
  PaStream *stream;
  PaError err;

  // Initialize PortAudio
  err = Pa_Initialize();
  if (err != paNoError) {
    fprintf(stderr, "Error: %s\n", Pa_GetErrorText(err));
    return 1;
  }

  // Open the default audio device
  stream = Pa_OpenDefaultStream(CHANNELS, CHANNELS, paFloat32, SAMPLE_RATE,
                                BLOCK_SIZE, paClipOff, callback, NULL);
  if (stream == NULL) {
    fprintf(stderr, "Error: %s\n", Pa_GetErrorText(err));
    return 1;
  }

  // Start the stream
  err = Pa_StartStream(stream);
  if (err != paNoError) {
    fprintf(stderr, "Error: %s\n", Pa_GetErrorText(err));
    return 1;
  }

  // Sleep for 5 seconds
  Pa_Sleep(5000);

  // Stop the stream
  err = Pa_StopStream(stream);
  if (err != paNoError) {
    fprintf(stderr, "Error: %s\n", Pa_GetErrorText(err));
    return 1;
  }

  // Close the stream
  err = Pa_CloseStream(stream);
  if (err != paNoError) {
    fprintf(stderr, "Error: %s\n", Pa_GetErrorText(err));
    return 1;
  }

  // Terminate PortAudio
  err = Pa_Terminate();
  if (err != paNoError) {
    fprintf(stderr, "Error: %s\n", Pa_GetErrorText(err));
    return 1;
  }

  return 0;
}