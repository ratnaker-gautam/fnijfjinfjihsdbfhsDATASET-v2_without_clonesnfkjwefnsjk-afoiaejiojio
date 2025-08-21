//GEMINI-pro DATASET v1.0 Category: Audio processing ; Style: irregular
// An auditory odyssey through a realm of sonic anarchy and synthesized euphoria.

#include <stdio.h>
#include <stdlib.h>
#include <portaudio.h>

typedef struct {
  float frequency;
  float amplitude;
  float phase;
} Oscillator;

Oscillator oscillators[16];

void fillBuffer(float *buffer, int numFrames) {
  for (int i = 0; i < numFrames; i++) {
    for (int j = 0; j < 16; j++) {
      oscillators[j].phase += oscillators[j].frequency;
      buffer[i] += oscillators[j].amplitude * sin(oscillators[j].phase);
    }
  }
}

int main(int argc, char **argv) {
  PaStream *stream;
  PaError err;

  err = Pa_Initialize();
  if (err != paNoError) {
    fprintf(stderr, "Error: %s\n", Pa_GetErrorText(err));
    return 1;
  }

  for (int i = 0; i < 16; i++) {
    oscillators[i].frequency = 200 + (i * 50);
    oscillators[i].amplitude = 0.5 / 16;
    oscillators[i].phase = 0;
  }

  err = Pa_OpenDefaultStream(&stream, 0, 1, paFloat32, 44100, 1024, fillBuffer, NULL);
  if (err != paNoError) {
    fprintf(stderr, "Error: %s\n", Pa_GetErrorText(err));
    return 1;
  }

  err = Pa_StartStream(stream);
  if (err != paNoError) {
    fprintf(stderr, "Error: %s\n", Pa_GetErrorText(err));
    return 1;
  }

  printf("Playing...\n");

  while (1) {
    err = Pa_IsStreamActive(stream);
    if (err < 0) {
      fprintf(stderr, "Error: %s\n", Pa_GetErrorText(err));
      return 1;
    } else if (err == 0) {
      break;
    }
  }

  err = Pa_StopStream(stream);
  if (err != paNoError) {
    fprintf(stderr, "Error: %s\n", Pa_GetErrorText(err));
    return 1;
  }

  err = Pa_Terminate();
  if (err != paNoError) {
    fprintf(stderr, "Error: %s\n", Pa_GetErrorText(err));
    return 1;
  }

  return 0;
}