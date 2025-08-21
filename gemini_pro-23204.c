//GEMINI-pro DATASET v1.0 Category: Audio processing ; Style: thoughtful
#include <portaudio.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define NUM_CHANNELS 2
#define SAMPLE_RATE 44100
#define FRAMES_PER_BUFFER 1024

typedef struct {
  float gain;
  float frequency;
} SineWave;

SineWave sineWaves[NUM_CHANNELS];

// Initialize the sine wave parameters
void initSineWaves() {
  for (int i = 0; i < NUM_CHANNELS; i++) {
    sineWaves[i].gain = 0.5;
    sineWaves[i].frequency = 440.0;
  }
}

// Generate a sine wave sample
float generateSineWaveSample(SineWave *sineWave, float time) {
  return sineWave->gain * sinf(2 * M_PI * sineWave->frequency * time);
}

// Audio callback function
int audioCallback(const void *inputBuffer, void *outputBuffer,
                  unsigned long framesPerBuffer,
                  const PaStreamCallbackTimeInfo *timeInfo,
                  PaStreamCallbackFlags statusFlags, void *userData) {
  float *out = (float *)outputBuffer;

  // Generate the sine wave samples
  for (unsigned long i = 0; i < framesPerBuffer; i++) {
    float time = (float)i / SAMPLE_RATE;
    for (int j = 0; j < NUM_CHANNELS; j++) {
      out[i * NUM_CHANNELS + j] = generateSineWaveSample(&sineWaves[j], time);
    }
  }

  return paContinue;
}

int main() {
  // Initialize PortAudio
  PaError err = Pa_Initialize();
  if (err != paNoError) {
    fprintf(stderr, "PortAudio error: %s\n", Pa_GetErrorText(err));
    return 1;
  }

  // Open the default audio output device
  PaStream *stream;
  err = Pa_OpenDefaultStream(&stream, 0, NUM_CHANNELS, paFloat32, SAMPLE_RATE,
                           FRAMES_PER_BUFFER, audioCallback, NULL);
  if (err != paNoError) {
    fprintf(stderr, "PortAudio error: %s\n", Pa_GetErrorText(err));
    Pa_Terminate();
    return 1;
  }

  // Initialize the sine wave parameters
  initSineWaves();

  // Start the audio stream
  err = Pa_StartStream(stream);
  if (err != paNoError) {
    fprintf(stderr, "PortAudio error: %s\n", Pa_GetErrorText(err));
    Pa_CloseStream(stream);
    Pa_Terminate();
    return 1;
  }

  // Wait for the user to press Enter
  printf("Press Enter to quit.\n");
  getchar();

  // Stop the audio stream
  err = Pa_StopStream(stream);
  if (err != paNoError) {
    fprintf(stderr, "PortAudio error: %s\n", Pa_GetErrorText(err));
  }

  // Close the audio stream
  err = Pa_CloseStream(stream);
  if (err != paNoError) {
    fprintf(stderr, "PortAudio error: %s\n", Pa_GetErrorText(err));
  }

  // Terminate PortAudio
  Pa_Terminate();

  return 0;
}