//GEMINI-pro DATASET v1.0 Category: Audio processing ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <portaudio.h>

// Define the sample rate and number of channels
#define SAMPLE_RATE (44100)
#define NUM_CHANNELS (1)

// Define the buffer size
#define BUFFER_SIZE (1024)

// Define the maximum amplitude
#define MAX_AMPLITUDE (0.99)

// Define the frequency of the sine wave
#define FREQUENCY (440)

// Define the callback function
static int callback(const void *inputBuffer, void *outputBuffer,
                   unsigned long framesPerBuffer,
                   const PaStreamCallbackTimeInfo *timeInfo,
                   PaStreamCallbackFlags statusFlags,
                   void *userData) {
  // Get the user data
  float *frequency = (float *)userData;

  // Get the input and output buffers
  float *in = (float *)inputBuffer;
  float *out = (float *)outputBuffer;

  // Process the audio
  for (unsigned int i = 0; i < framesPerBuffer; i++) {
    // Generate the sine wave
    out[i] = sin(2 * M_PI * *frequency * i / SAMPLE_RATE) * MAX_AMPLITUDE;
  }

  // Return the number of frames processed
  return framesPerBuffer;
}

int main(int argc, char *argv[]) {
  // Check the command line arguments
  if (argc != 2) {
    printf("Usage: %s <frequency>\n", argv[0]);
    return -1;
  }

  // Parse the command line arguments
  float frequency = atof(argv[1]);

  // Initialize PortAudio
  PaError err = Pa_Initialize();
  if (err != paNoError) {
    printf("Error: %s\n", Pa_GetErrorText(err));
    return -1;
  }

  // Open the audio stream
  PaStream *stream;
  err = Pa_OpenDefaultStream(&stream, NUM_CHANNELS, NUM_CHANNELS, paFloat32, SAMPLE_RATE,
                            BUFFER_SIZE, callback, &frequency);
  if (err != paNoError) {
    printf("Error: %s\n", Pa_GetErrorText(err));
    Pa_Terminate();
    return -1;
  }

  // Start the audio stream
  err = Pa_StartStream(stream);
  if (err != paNoError) {
    printf("Error: %s\n", Pa_GetErrorText(err));
    Pa_CloseStream(stream);
    Pa_Terminate();
    return -1;
  }

  // Wait for the user to press a key
  printf("Press any key to quit.\n");
  getchar();

  // Stop the audio stream
  err = Pa_StopStream(stream);
  if (err != paNoError) {
    printf("Error: %s\n", Pa_GetErrorText(err));
    Pa_CloseStream(stream);
    Pa_Terminate();
    return -1;
  }

  // Close the audio stream
  err = Pa_CloseStream(stream);
  if (err != paNoError) {
    printf("Error: %s\n", Pa_GetErrorText(err));
    Pa_Terminate();
    return -1;
  }

  // Terminate PortAudio
  Pa_Terminate();

  return 0;
}