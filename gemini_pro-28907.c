//GEMINI-pro DATASET v1.0 Category: Audio processing ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>
#include <complex.h>
#include <portaudio.h>

#define NUM_SECONDS   (5)
#define SAMPLE_RATE   (44100)
#define FRAMES_PER_BUFFER  (64)

#define TABLE_SIZE   (2048)

typedef struct {
  float *table;
  int size;
} SineTable;

SineTable *createSineTable(int size) {
  SineTable *table = malloc(sizeof(SineTable));
  table->size = size;
  table->table = malloc(sizeof(float) * size);

  for (int i = 0; i < size; i++) {
    table->table[i] = sin(2 * M_PI * i / size);
  }

  return table;
}

void destroySineTable(SineTable *table) {
  free(table->table);
  free(table);
}

typedef struct {
  SineTable *sineTable;
  float frequency;
  float phase;
} Oscillator;

Oscillator *createOscillator(SineTable *sineTable, float frequency) {
  Oscillator *oscillator = malloc(sizeof(Oscillator));
  oscillator->sineTable = sineTable;
  oscillator->frequency = frequency;
  oscillator->phase = 0;

  return oscillator;
}

void destroyOscillator(Oscillator *oscillator) {
  free(oscillator);
}

void processAudio(float *buffer, int numFrames, void *userData) {
  Oscillator *oscillator = (Oscillator *)userData;

  for (int i = 0; i < numFrames; i++) {
    oscillator->phase += oscillator->frequency / SAMPLE_RATE;
    if (oscillator->phase >= 1.0) {
      oscillator->phase -= 1.0;
    }

    buffer[i] = oscillator->sineTable->table[(int)(oscillator->phase * oscillator->sineTable->size)];
  }
}

int main(int argc, char **argv) {
  SineTable *sineTable = createSineTable(TABLE_SIZE);

  Oscillator *oscillator = createOscillator(sineTable, 440.0);

  PaStream *stream;
  PaError err;

  err = Pa_Initialize();
  if (err != paNoError) {
    fprintf(stderr, "Error initializing PortAudio: %s\n", Pa_GetErrorText(err));
    return 1;
  }

  err = Pa_OpenDefaultStream(&stream, 0, 1, paFloat32, SAMPLE_RATE, FRAMES_PER_BUFFER, processAudio, oscillator);
  if (err != paNoError) {
    fprintf(stderr, "Error opening default stream: %s\n", Pa_GetErrorText(err));
    return 1;
  }

  err = Pa_StartStream(stream);
  if (err != paNoError) {
    fprintf(stderr, "Error starting stream: %s\n", Pa_GetErrorText(err));
    return 1;
  }

  Pa_Sleep(NUM_SECONDS * 1000);

  err = Pa_StopStream(stream);
  if (err != paNoError) {
    fprintf(stderr, "Error stopping stream: %s\n", Pa_GetErrorText(err));
    return 1;
  }

  err = Pa_CloseStream(stream);
  if (err != paNoError) {
    fprintf(stderr, "Error closing stream: %s\n", Pa_GetErrorText(err));
    return 1;
  }

  Pa_Terminate();

  destroyOscillator(oscillator);
  destroySineTable(sineTable);

  return 0;
}