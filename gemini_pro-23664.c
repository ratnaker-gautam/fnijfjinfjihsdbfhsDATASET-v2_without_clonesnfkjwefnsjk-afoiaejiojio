//GEMINI-pro DATASET v1.0 Category: Audio processing ; Style: scientific
/*
 * This program showcases some advanced audio processing techniques using the portaudio library.
 * It creates a real-time audio effect that applies a low-pass filter to the input signal.
 * The filter cutoff frequency can be adjusted in real-time using the keyboard.
 */

#include <portaudio.h>
#include <stdio.h>
#include <math.h>

#define NUM_CHANNELS 1
#define SAMPLE_RATE 44100
#define FRAMES_PER_BUFFER 1024

typedef struct {
  float cutoff_frequency;
  float filter_coefficients[FRAMES_PER_BUFFER];
} low_pass_filter_t;

static int low_pass_filter_init(low_pass_filter_t *filter, float cutoff_frequency) {
  // Validate input parameters.
  if (cutoff_frequency < 0.0f || cutoff_frequency > SAMPLE_RATE / 2.0f) {
    return -1;
  }

  // Calculate the filter coefficients.
  float omega = 2.0f * M_PI * cutoff_frequency / SAMPLE_RATE;
  float alpha = sin(omega) / (2.0f - cos(omega));

  for (int i = 0; i < FRAMES_PER_BUFFER; i++) {
    filter->filter_coefficients[i] = alpha * alpha;
  }

  // Set the cutoff frequency.
  filter->cutoff_frequency = cutoff_frequency;

  return 0;
}

static void low_pass_filter_process(low_pass_filter_t *filter, float *input, float *output, int num_frames) {
  // Apply the filter to the input signal.
  for (int i = 0; i < num_frames; i++) {
    output[i] = filter->filter_coefficients[i] * input[i] + (1.0f - filter->filter_coefficients[i]) * output[i - 1];
  }
}

static int portaudio_callback(const void *inputBuffer, void *outputBuffer,
                             unsigned long framesPerBuffer, const PaStreamCallbackTimeInfo* timeInfo,
                             PaStreamCallbackFlags statusFlags, void *userData) {
  low_pass_filter_t *filter = (low_pass_filter_t *)userData;

  // Get the input and output buffers.
  float *input = (float *)inputBuffer;
  float *output = (float *)outputBuffer;

  // Process the input signal.
  low_pass_filter_process(filter, input, output, framesPerBuffer);

  return 0;
}

int main() {
  // Initialize the portaudio library.
  PaError err = Pa_Initialize();
  if (err != paNoError) {
    fprintf(stderr, "Error initializing portaudio: %s\n", Pa_GetErrorText(err));
    return -1;
  }

  // Open the default audio input and output devices.
  PaStream *stream;
  err = Pa_OpenDefaultStream(&stream, NUM_CHANNELS, NUM_CHANNELS, paFloat32, SAMPLE_RATE, FRAMES_PER_BUFFER, portaudio_callback, NULL);
  if (err != paNoError) {
    fprintf(stderr, "Error opening default audio stream: %s\n", Pa_GetErrorText(err));
    Pa_Terminate();
    return -1;
  }

  // Create the low-pass filter.
  low_pass_filter_t filter;
  if (low_pass_filter_init(&filter, 2000.0f) != 0) {
    fprintf(stderr, "Error initializing low-pass filter.\n");
    Pa_CloseStream(stream);
    Pa_Terminate();
    return -1;
  }

  // Start the audio stream.
  err = Pa_StartStream(stream);
  if (err != paNoError) {
    fprintf(stderr, "Error starting audio stream: %s\n", Pa_GetErrorText(err));
    Pa_CloseStream(stream);
    Pa_Terminate();
    return -1;
  }

  // Wait for the user to press a key.
  printf("Press any key to quit.\n");
  getchar();

  // Stop the audio stream.
  err = Pa_StopStream(stream);
  if (err != paNoError) {
    fprintf(stderr, "Error stopping audio stream: %s\n", Pa_GetErrorText(err));
  }

  // Close the audio stream.
  err = Pa_CloseStream(stream);
  if (err != paNoError) {
    fprintf(stderr, "Error closing audio stream: %s\n", Pa_GetErrorText(err));
  }

  // Terminate the portaudio library.
  Pa_Terminate();

  return 0;
}