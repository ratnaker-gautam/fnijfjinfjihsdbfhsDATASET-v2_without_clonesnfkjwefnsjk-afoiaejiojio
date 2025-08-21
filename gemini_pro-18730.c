//GEMINI-pro DATASET v1.0 Category: Audio processing ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>
#include <portaudio.h>

#define NUM_CHANNELS 2
#define SAMPLE_RATE 44100
#define FRAMES_PER_BUFFER 1024

typedef struct {
  double mean;
  double stddev;
  double skewness;
  double kurtosis;
} stats_t;

stats_t calculate_stats(const double *data, int num_samples) {
  double sum = 0.0;
  double sum_sq = 0.0;
  double sum_cube = 0.0;
  double sum_fourth = 0.0;
  for (int i = 0; i < num_samples; i++) {
    sum += data[i];
    sum_sq += data[i] * data[i];
    sum_cube += data[i] * data[i] * data[i];
    sum_fourth += data[i] * data[i] * data[i] * data[i];
  }
  double mean = sum / num_samples;
  double stddev = sqrt((sum_sq / num_samples) - (mean * mean));
  double skewness = ((sum_cube / num_samples) - (3 * mean * sum_sq / num_samples) + (2 * mean * mean * mean)) / (stddev * stddev * stddev);
  double kurtosis = ((sum_fourth / num_samples) - (4 * mean * sum_cube / num_samples) + (6 * mean * mean * sum_sq / num_samples) - (3 * mean * mean * mean * mean)) / (stddev * stddev * stddev * stddev);
  return (stats_t){mean, stddev, skewness, kurtosis};
}

int main(int argc, char *argv[]) {
  PaStream *stream;
  PaError err;

  err = Pa_Initialize();
  if (err != paNoError) goto error;

  err = Pa_OpenDefaultStream(&stream, NUM_CHANNELS, paFloat32, SAMPLE_RATE, FRAMES_PER_BUFFER, paClipOff, NULL, NULL);
  if (err != paNoError) goto error;

  err = Pa_StartStream(stream);
  if (err != paNoError) goto error;

  double *buffer = malloc(sizeof(double) * NUM_CHANNELS * FRAMES_PER_BUFFER);
  if (buffer == NULL) goto error;

  while (1) {
    err = Pa_ReadStream(stream, buffer, FRAMES_PER_BUFFER);
    if (err != paNoError) goto error;

    stats_t stats = calculate_stats(buffer, NUM_CHANNELS * FRAMES_PER_BUFFER);
    printf("Mean: %f, Stddev: %f, Skewness: %f, Kurtosis: %f\n", stats.mean, stats.stddev, stats.skewness, stats.kurtosis);
  }

error:
  Pa_Terminate();
  free(buffer);
  return err;
}