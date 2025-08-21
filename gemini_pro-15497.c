//GEMINI-pro DATASET v1.0 Category: Audio processing ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <portaudio.h>

#define BUFFER_SIZE 1024

// A callback function that will be called by PortAudio to fill the output buffer.
int callback(const void *inputBuffer, void *outputBuffer,
             unsigned long framesPerBuffer,
             const PaStreamCallbackTimeInfo* timeInfo,
             PaStreamCallbackFlags statusFlags,
             void *userData) {

  // Get the user data (a pointer to a struct containing the audio data).
  struct AudioData *audioData = (struct AudioData *)userData;

  // Get the input and output buffers.
  float *input = (float *)inputBuffer;
  float *output = (float *)outputBuffer;

  // Process the audio data.
  for (unsigned int i = 0; i < framesPerBuffer; i++) {

    // Get the left and right input samples.
    float leftInput = input[2*i];
    float rightInput = input[2*i+1];

    // Apply a simple delay effect to the input samples.
    float leftOutput = leftInput * 0.5f + rightInput * 0.5f;
    float rightOutput = rightInput * 0.5f + leftInput * 0.5f;

    // Write the output samples to the output buffer.
    output[2*i] = leftOutput;
    output[2*i+1] = rightOutput;
  }

  // Return PaContinue to indicate that the callback should continue.
  return paContinue;
}

// A struct to store the audio data.
typedef struct AudioData {

  // The sample rate of the audio.
  float sampleRate;

  // The number of channels in the audio.
  int numChannels;

  // The buffer size in frames.
  unsigned int bufferSize;

  // The input buffer.
  float *inputBuffer;

  // The output buffer.
  float *outputBuffer;

} AudioData;

int main(int argc, char *argv[]) {

  // Initialize the PortAudio library.
  Pa_Initialize();

  // Open a stream for recording and playback.
  PaStream *stream;
  Pa_OpenDefaultStream(&stream, 2, 2, paFloat32, 44100, BUFFER_SIZE, callback, NULL);

  // Start the stream.
  Pa_StartStream(stream);

  // Wait for the user to press a key.
  getchar();

  // Stop the stream.
  Pa_StopStream(stream);

  // Close the stream.
  Pa_CloseStream(stream);

  // Terminate the PortAudio library.
  Pa_Terminate();

  return 0;
}