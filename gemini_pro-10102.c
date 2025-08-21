//GEMINI-pro DATASET v1.0 Category: Audio processing ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>
#include <portaudio.h>

#define NUM_CHANNELS 2
#define SAMPLE_RATE 44100
#define FRAMES_PER_BUFFER 1024
#define NUM_SECONDS 5

typedef struct {
  float *inputBuffer;
  float *outputBuffer;
  int bufferSize;
  int numChannels;
  int sampleRate;
  int numSeconds;
} AudioData;

void initAudioData(AudioData *audioData) {
  audioData->inputBuffer = (float *)malloc(sizeof(float) * audioData->bufferSize * audioData->numChannels);
  audioData->outputBuffer = (float *)malloc(sizeof(float) * audioData->bufferSize * audioData->numChannels);
  audioData->bufferSize = FRAMES_PER_BUFFER;
  audioData->numChannels = NUM_CHANNELS;
  audioData->sampleRate = SAMPLE_RATE;
  audioData->numSeconds = NUM_SECONDS;
}

void freeAudioData(AudioData *audioData) {
  free(audioData->inputBuffer);
  free(audioData->outputBuffer);
}

int recordAudio(AudioData *audioData) {
  int numSamples = audioData->bufferSize * audioData->numChannels;
  int numFrames = audioData->numSeconds * audioData->sampleRate / audioData->bufferSize;
  int err;

  PaStream *stream;
  PaError paErr;

  paErr = Pa_Initialize();
  if (paErr != paNoError) goto error;

  paErr = Pa_OpenDefaultStream(&stream, audioData->numChannels, 0, paFloat32, audioData->sampleRate, audioData->bufferSize, NULL, NULL);
  if (paErr != paNoError) goto error;

  for (int i = 0; i < numFrames; i++) {
    paErr = Pa_ReadStream(stream, audioData->inputBuffer, audioData->bufferSize);
    if (paErr != paNoError) goto error;
  }

  paErr = Pa_CloseStream(stream);
  if (paErr != paNoError) goto error;

  Pa_Terminate();

  return 0;

error:
  Pa_Terminate();
  fprintf(stderr, "An error occurred while recording audio: %s\n", Pa_GetErrorText(paErr));
  return -1;
}

int processAudio(AudioData *audioData) {
  int numSamples = audioData->bufferSize * audioData->numChannels;
  int numFrames = audioData->numSeconds * audioData->sampleRate / audioData->bufferSize;

  for (int i = 0; i < numFrames; i++) {
    for (int j = 0; j < numSamples; j++) {
      audioData->outputBuffer[j] = audioData->inputBuffer[j] * 0.5;
    }
  }

  return 0;
}

int playbackAudio(AudioData *audioData) {
  int numSamples = audioData->bufferSize * audioData->numChannels;
  int numFrames = audioData->numSeconds * audioData->sampleRate / audioData->bufferSize;
  int err;

  PaStream *stream;
  PaError paErr;

  paErr = Pa_Initialize();
  if (paErr != paNoError) goto error;

  paErr = Pa_OpenDefaultStream(&stream, 0, audioData->numChannels, paFloat32, audioData->sampleRate, audioData->bufferSize, NULL, NULL);
  if (paErr != paNoError) goto error;

  for (int i = 0; i < numFrames; i++) {
    paErr = Pa_WriteStream(stream, audioData->outputBuffer, audioData->bufferSize);
    if (paErr != paNoError) goto error;
  }

  paErr = Pa_CloseStream(stream);
  if (paErr != paNoError) goto error;

  Pa_Terminate();

  return 0;

error:
  Pa_Terminate();
  fprintf(stderr, "An error occurred while playing back audio: %s\n", Pa_GetErrorText(paErr));
  return -1;
}

int main() {
  AudioData audioData;
  int err;

  initAudioData(&audioData);

  err = recordAudio(&audioData);
  if (err != 0) goto error;

  err = processAudio(&audioData);
  if (err != 0) goto error;

  err = playbackAudio(&audioData);
  if (err != 0) goto error;

  freeAudioData(&audioData);

  return 0;

error:
  freeAudioData(&audioData);
  return -1;
}