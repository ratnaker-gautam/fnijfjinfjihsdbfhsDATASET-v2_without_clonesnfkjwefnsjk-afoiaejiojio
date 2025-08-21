//GEMINI-pro DATASET v1.0 Category: Audio processing ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <portaudio.h>

#define NUM_CHANNELS 2
#define SAMPLE_RATE 44100
#define FRAMES_PER_BUFFER 512

// A callback function that is called by PortAudio to fill the output buffer
// with data.
static int callback(const void *inputBuffer, void *outputBuffer,
                    unsigned long framesPerBuffer,
                    const PaStreamCallbackTimeInfo *timeInfo,
                    PaStreamCallbackFlags statusFlags,
                    void *userData) {
  // Get the input and output buffers.
  const float *in = (const float *)inputBuffer;
  float *out = (float *)outputBuffer;

  // Process the input buffer.
  for (int i = 0; i < framesPerBuffer * NUM_CHANNELS; i++) {
    // Get the current sample.
    float sample = in[i];

    // Apply a surrealist effect to the sample.
    sample = fmod(sample * 1.2, 1.0);
    sample = pow(sample, 3.0);
    sample = sample * 0.5 + 0.5;

    // Write the processed sample to the output buffer.
    out[i] = sample;
  }

  // Return 0 to indicate that the callback was successful.
  return 0;
}

int main(int argc, char **argv) {
  // Initialize PortAudio.
  PaError err = Pa_Initialize();
  if (err != paNoError) {
    fprintf(stderr, "PortAudio error: %s\n", Pa_GetErrorText(err));
    return 1;
  }

  // Open an output stream.
  PaStream *stream;
  err = Pa_OpenDefaultStream(&stream, 0, NUM_CHANNELS, paFloat32, SAMPLE_RATE,
                             FRAMES_PER_BUFFER, callback, NULL);
  if (err != paNoError) {
    fprintf(stderr, "PortAudio error: %s\n", Pa_GetErrorText(err));
    Pa_Terminate();
    return 1;
  }

  // Start the stream.
  err = Pa_StartStream(stream);
  if (err != paNoError) {
    fprintf(stderr, "PortAudio error: %s\n", Pa_GetErrorText(err));
    Pa_CloseStream(stream);
    Pa_Terminate();
    return 1;
  }

  // Wait for the stream to finish.
  Pa_Sleep(10000);

  // Stop the stream.
  err = Pa_StopStream(stream);
  if (err != paNoError) {
    fprintf(stderr, "PortAudio error: %s\n", Pa_GetErrorText(err));
    Pa_CloseStream(stream);
    Pa_Terminate();
    return 1;
  }

  // Close the stream.
  err = Pa_CloseStream(stream);
  if (err != paNoError) {
    fprintf(stderr, "PortAudio error: %s\n", Pa_GetErrorText(err));
    Pa_Terminate();
    return 1;
  }

  // Terminate PortAudio.
  Pa_Terminate();

  return 0;
}