//GEMINI-pro DATASET v1.0 Category: Audio processing ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <portaudio.h>

// Define the sample rate
#define SAMPLE_RATE 44100
// Define the number of channels
#define NUM_CHANNELS 2
// Define the buffer size
#define BUFFER_SIZE 1024

// *** IMPLEMENT A TRIVIAL FFT FUNCTION ***
//
// This is absolutely not optimized, uses a naive implementation and operates on real input.
// It may be the slowest FFT implementation on Earth.
// It is also O(n^2) in terms of complexity as we're using a naive nested loop.
// However it works, it doesn't use any expensive libraries and it's so simple you can easily understand the FFT algorithm from this code.
//
// The data parameter represents a real signal with N samples.
// The result represents the complex-valued FFT of the input signal, where the real and imaginary parts are interleaved.
// The returned array is of size 2N.
//
int realFFT(float *data, int N, float *result) {
  int i, k;
  for (k = 0; k < N; k++) {  // For each output element
    float sumreal = 0;
    float sumimag = 0;
    float angle = 2 * M_PI * k / N;
    for (i = 0; i < N; i++) {  // For each input element
      sumreal += data[i] * cos(angle * i);
      sumimag += data[i] * sin(angle * i);
    }
    result[2 * k] = sumreal;
    result[2 * k + 1] = sumimag;
  }
  return 0;
}

// This function converts a complex signal to a magnitude spectrum
void complexToMagnitudeSpectrum(float *complex, int N, float *magnitude) {
  int i;
  for (i = 0; i < N; i++) {
    magnitude[i] = sqrt(complex[2 * i] * complex[2 * i] + complex[2 * i + 1] * complex[2 * i + 1]);
  }
}

// This is the callback function for PortAudio.
// It is called by the PortAudio engine whenever it needs more data.
int recordCallback(const void *input, void *output, unsigned long framesPerBuffer,
                 const PaStreamCallbackTimeInfo *timeInfo,
                 PaStreamCallbackFlags statusFlags, void *userData) {
  // Cast the input and output buffers to float pointers
  const float *in = (const float *)input;
  float *out = (float *)output;

  // Perform a trivial Fast Fourier Transform on the input buffer
  float fftBuffer[2 * BUFFER_SIZE];
  realFFT((float *)in, BUFFER_SIZE, fftBuffer);

  // Convert the complex FFT result to a magnitude spectrum
  float magnitudeSpectrum[BUFFER_SIZE];
  complexToMagnitudeSpectrum(fftBuffer, BUFFER_SIZE, magnitudeSpectrum);

  // Do something with the magnitude spectrum, e.g. write it to a file or display it on a graph

  // Zero out the output buffer
  memset(out, 0, sizeof(float) * 2 * BUFFER_SIZE);

  return paContinue;
}

int main() {
  // Initialize PortAudio
  PaError err = Pa_Initialize();
  if (err != paNoError) {
    fprintf(stderr, "Error initializing PortAudio: %s\n", Pa_GetErrorText(err));
    return -1;
  }

  // Open the default input device
  PaStream *stream;
  err = Pa_OpenDefaultStream(&stream, NUM_CHANNELS, NUM_CHANNELS, paFloat32, SAMPLE_RATE, BUFFER_SIZE, recordCallback, NULL);
  if (err != paNoError) {
    fprintf(stderr, "Error opening input stream: %s\n", Pa_GetErrorText(err));
    Pa_Terminate();
    return -1;
  }

  // Start the stream
  err = Pa_StartStream(stream);
  if (err != paNoError) {
    fprintf(stderr, "Error starting stream: %s\n", Pa_GetErrorText(err));
    Pa_CloseStream(stream);
    Pa_Terminate();
    return -1;
  }

  // Keep the stream running until the user presses a key
  printf("Press any key to stop recording\n");
  getchar();

  // Stop the stream
  err = Pa_StopStream(stream);
  if (err != paNoError) {
    fprintf(stderr, "Error stopping stream: %s\n", Pa_GetErrorText(err));
  }

  // Close the stream
  err = Pa_CloseStream(stream);
  if (err != paNoError) {
    fprintf(stderr, "Error closing stream: %s\n", Pa_GetErrorText(err));
  }

  // Terminate PortAudio
  Pa_Terminate();

  return 0;
}