//GEMINI-pro DATASET v1.0 Category: Audio processing ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <pthread.h>
#include <portaudio.h>

#define NUM_PLAYERS 4
#define SAMPLE_RATE 44100
#define FRAMES_PER_BUFFER 512

typedef struct {
  int index;
  int score;
} player_t;

player_t players[NUM_PLAYERS];

pthread_mutex_t mutex;
pthread_cond_t cond;
int current_player = 0;

static int callback(const void *inputBuffer, void *outputBuffer,
                    unsigned long framesPerBuffer,
                    const PaStreamCallbackTimeInfo *timeInfo,
                    PaStreamCallbackFlags statusFlags,
                    void *userData) {
  int i;
  float *out = (float *)outputBuffer;

  pthread_mutex_lock(&mutex);
  while (current_player != players[i].index) {
    pthread_cond_wait(&cond, &mutex);
  }

  for (i = 0; i < framesPerBuffer; i++) {
    out[i] = (float)rand() / RAND_MAX;
  }

  pthread_mutex_unlock(&mutex);

  return paContinue;
}

static void *player_thread(void *arg) {
  int index = *(int *)arg;
  PaStream *stream;
  PaError err;

  err = Pa_OpenDefaultStream(&stream, 0, 1, paFloat32, SAMPLE_RATE,
                             FRAMES_PER_BUFFER, callback, NULL);
  if (err != paNoError) {
    fprintf(stderr, "Error opening stream: %s\n", Pa_GetErrorText(err));
    exit(1);
  }

  err = Pa_StartStream(stream);
  if (err != paNoError) {
    fprintf(stderr, "Error starting stream: %s\n", Pa_GetErrorText(err));
    exit(1);
  }

  while (1) {
    pthread_mutex_lock(&mutex);
    current_player = index;
    pthread_cond_signal(&cond);
    pthread_mutex_unlock(&mutex);
    sleep(1);
  }

  err = Pa_CloseStream(stream);
  if (err != paNoError) {
    fprintf(stderr, "Error closing stream: %s\n", Pa_GetErrorText(err));
  }

  return NULL;
}

int main(int argc, char **argv) {
  int i;
  pthread_t threads[NUM_PLAYERS];

  pthread_mutex_init(&mutex, NULL);
  pthread_cond_init(&cond, NULL);

  for (i = 0; i < NUM_PLAYERS; i++) {
    players[i].index = i;
    players[i].score = 0;
    pthread_create(&threads[i], NULL, player_thread, &players[i].index);
  }

  for (i = 0; i < NUM_PLAYERS; i++) {
    pthread_join(threads[i], NULL);
  }

  pthread_mutex_destroy(&mutex);
  pthread_cond_destroy(&cond);

  return 0;
}