//GEMINI-pro DATASET v1.0 Category: Audio processing ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <portaudio.h>

#define SAMPLE_RATE (44100)
#define FRAMES_PER_BUFFER (512)

typedef struct {
  int index;
  float *buffer;
  int bufferSize;
} MyData;

static int callback(const void *inputBuffer, void *outputBuffer,
                    unsigned long framesPerBuffer,
                    const PaStreamCallbackTimeInfo *timeInfo,
                    PaStreamCallbackFlags statusFlags, void *userData) {
  MyData *data = (MyData *)userData;
  float *out = (float *)outputBuffer;

  (void)inputBuffer; /* Prevent unused variable warning. */

  for (unsigned int i = 0; i < framesPerBuffer; i++) {
    *out++ = data->buffer[data->index++];
    if (data->index >= data->bufferSize) { data->index = 0; }
  }

  return paContinue;
}

int main(int argc, char *argv[]) {
  PaStream *stream;
  PaError err;
  MyData data;

  if (argc != 2) {
    fprintf(stderr, "Usage: %s <input_file>\n", argv[0]);
    return 1;
  }

  FILE *fp = fopen(argv[1], "rb");
  if (!fp) {
    fprintf(stderr, "Error opening input file: %s\n", argv[1]);
    return 1;
  }

  fseek(fp, 0, SEEK_END);
  data.bufferSize = ftell(fp) / sizeof(float);
  rewind(fp);

  data.buffer = (float *)malloc(data.bufferSize * sizeof(float));
  if (!data.buffer) {
    fprintf(stderr, "Error allocating memory for buffer.\n");
    fclose(fp);
    return 1;
  }

  fread(data.buffer, sizeof(float), data.bufferSize, fp);
  fclose(fp);

  data.index = 0;

  err = Pa_Initialize();
  if (err != paNoError) {
    fprintf(stderr, "Error initializing PortAudio: %s\n", Pa_GetErrorText(err));
    free(data.buffer);
    return 1;
  }

  err = Pa_OpenDefaultStream(&stream, 0, 1, paFloat32, SAMPLE_RATE,
                            FRAMES_PER_BUFFER, callback, &data);
  if (err != paNoError) {
    fprintf(stderr, "Error opening stream: %s\n", Pa_GetErrorText(err));
    Pa_Terminate();
    free(data.buffer);
    return 1;
  }

  err = Pa_StartStream(stream);
  if (err != paNoError) {
    fprintf(stderr, "Error starting stream: %s\n", Pa_GetErrorText(err));
    Pa_CloseStream(stream);
    Pa_Terminate();
    free(data.buffer);
    return 1;
  }

  printf("Press any key to quit.\n");
  getchar();

  err = Pa_StopStream(stream);
  if (err != paNoError) {
    fprintf(stderr, "Error stopping stream: %s\n", Pa_GetErrorText(err));
  }

  err = Pa_CloseStream(stream);
  if (err != paNoError) {
    fprintf(stderr, "Error closing stream: %s\n", Pa_GetErrorText(err));
  }

  Pa_Terminate();
  free(data.buffer);

  return 0;
}