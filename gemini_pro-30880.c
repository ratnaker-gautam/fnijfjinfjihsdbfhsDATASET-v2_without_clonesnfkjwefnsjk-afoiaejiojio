//GEMINI-pro DATASET v1.0 Category: Audio processing ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <portaudio.h>

// Define the sample rate and number of channels
const int SAMPLE_RATE = 44100;
const int NUM_CHANNELS = 2;

// Define the callback function that will be called by PortAudio to process audio data
static int callback(const void *inputBuffer, void *outputBuffer,
                    unsigned long frameCount, const PaStreamCallbackTimeInfo *timeInfo,
                    PaStreamCallbackFlags statusFlags, void *userData) {
  // Get the input and output buffers
  const float *input = (const float *)inputBuffer;
  float *output = (float *)outputBuffer;

  // Process the audio data
  for (int i = 0; i < frameCount * NUM_CHANNELS; i++) {
    // Apply a simple delay effect
    output[i] = input[i] * 0.5 + output[i - NUM_CHANNELS] * 0.5;
  }

  // Return paContinue to tell PortAudio that we want to continue processing audio data
  return paContinue;
}

int main() {
  // Initialize PortAudio
  PaError err = Pa_Initialize();
  if (err != paNoError) {
    fprintf(stderr, "PortAudio error: %s\n", Pa_GetErrorText(err));
    return EXIT_FAILURE;
  }

  // Open a stream for recording and playback
  PaStream *stream;
  err = Pa_OpenDefaultStream(&stream, NUM_CHANNELS, NUM_CHANNELS, paFloat32, SAMPLE_RATE,
                            paFramesPerBufferUnspecified, callback, NULL);
  if (err != paNoError) {
    fprintf(stderr, "PortAudio error: %s\n", Pa_GetErrorText(err));
    Pa_Terminate();
    return EXIT_FAILURE;
  }

  // Start the stream
  err = Pa_StartStream(stream);
  if (err != paNoError) {
    fprintf(stderr, "PortAudio error: %s\n", Pa_GetErrorText(err));
    Pa_CloseStream(stream);
    Pa_Terminate();
    return EXIT_FAILURE;
  }

  // Keep the program running until the user presses Enter
  printf("Press Enter to stop the program.\n");
  getchar();

  // Stop the stream
  err = Pa_StopStream(stream);
  if (err != paNoError) {
    fprintf(stderr, "PortAudio error: %s\n", Pa_GetErrorText(err));
    Pa_CloseStream(stream);
    Pa_Terminate();
    return EXIT_FAILURE;
  }

  // Close the stream
  err = Pa_CloseStream(stream);
  if (err != paNoError) {
    fprintf(stderr, "PortAudio error: %s\n", Pa_GetErrorText(err));
    Pa_Terminate();
    return EXIT_FAILURE;
  }

  // Terminate PortAudio
  Pa_Terminate();

  return EXIT_SUCCESS;
}