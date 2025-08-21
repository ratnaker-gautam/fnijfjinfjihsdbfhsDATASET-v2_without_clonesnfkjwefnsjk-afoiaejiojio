//GEMINI-pro DATASET v1.0 Category: Audio processing ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <portaudio.h>

// Define the number of channels and the sample rate.
#define NUM_CHANNELS 2
#define SAMPLE_RATE 44100

// Define the size of the buffer.
#define BUFFER_SIZE 1024

// Define the callback function.
static int callback(const void *inputBuffer, void *outputBuffer,
                    unsigned long framesPerBuffer,
                    const PaStreamCallbackTimeInfo* timeInfo,
                    PaStreamCallbackFlags statusFlags,
                    void *userData)
{
  // Get the input buffer.
  const float *input = (const float *)inputBuffer;

  // Get the output buffer.
  float *output = (float *)outputBuffer;

  // Process the input buffer.
  for (int i = 0; i < framesPerBuffer; i++)
  {
    // Get the left and right input samples.
    float leftIn = input[2*i];
    float rightIn = input[2*i+1];

    // Get the average input sample.
    float avgIn = (leftIn + rightIn) / 2.0f;

    // Get the left and right output samples.
    float leftOut = avgIn;
    float rightOut = avgIn;

    // Set the left and right output samples.
    output[2*i] = leftOut;
    output[2*i+1] = rightOut;
  }

  // Return the number of frames processed.
  return framesPerBuffer;
}

int main(int argc, char **argv)
{
  // Initialize PortAudio.
  PaError err = Pa_Initialize();
  if (err != paNoError)
  {
    fprintf(stderr, "Error initializing PortAudio: %s\n", Pa_GetErrorText(err));
    return err;
  }

  // Open the default input and output devices.
  PaStream *stream;
  err = Pa_OpenDefaultStream(&stream, NUM_CHANNELS, NUM_CHANNELS, paFloat32, SAMPLE_RATE, BUFFER_SIZE, callback, NULL);
  if (err != paNoError)
  {
    fprintf(stderr, "Error opening default stream: %s\n", Pa_GetErrorText(err));
    Pa_Terminate();
    return err;
  }

  // Start the stream.
  err = Pa_StartStream(stream);
  if (err != paNoError)
  {
    fprintf(stderr, "Error starting stream: %s\n", Pa_GetErrorText(err));
    Pa_CloseStream(stream);
    Pa_Terminate();
    return err;
  }

  // Wait for the user to press enter.
  printf("Press enter to quit.\n");
  getchar();

  // Stop the stream.
  err = Pa_StopStream(stream);
  if (err != paNoError)
  {
    fprintf(stderr, "Error stopping stream: %s\n", Pa_GetErrorText(err));
    Pa_CloseStream(stream);
    Pa_Terminate();
    return err;
  }

  // Close the stream.
  err = Pa_CloseStream(stream);
  if (err != paNoError)
  {
    fprintf(stderr, "Error closing stream: %s\n", Pa_GetErrorText(err));
    Pa_Terminate();
    return err;
  }

  // Terminate PortAudio.
  Pa_Terminate();

  return 0;
}