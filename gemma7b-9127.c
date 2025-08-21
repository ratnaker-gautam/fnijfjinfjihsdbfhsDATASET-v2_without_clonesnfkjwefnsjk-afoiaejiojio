//Gemma-7B DATASET v1.0 Category: Audio processing ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SAMPLE_RATE 44100
#define BUFFER_SIZE 1024
#define GAIN 1.5

typedef struct {
  short samples[BUFFER_SIZE];
  int head, tail;
} Buffer;

void buffer_init(Buffer *b) {
  b->head = 0;
  b->tail = -1;
}

void buffer_add(Buffer *b, short sample) {
  b->samples[++b->tail] = sample;
  if (b->tail == b->head - 1) {
    b->head = (b->head + 1) % BUFFER_SIZE;
  }
}

short buffer_get(Buffer *b) {
  return b->samples[b->head];
}

int main() {
  Buffer b;
  buffer_init(&b);

  short sample_rate = SAMPLE_RATE;
  short samples[BUFFER_SIZE];

  for (int i = 0; i < BUFFER_SIZE; i++) {
    samples[i] = sin(i / sample_rate) * GAIN;
  }

  for (int i = 0; i < BUFFER_SIZE; i++) {
    buffer_add(&b, samples[i]);
  }

  for (int i = 0; i < BUFFER_SIZE; i++) {
    samples[i] = buffer_get(&b);
  }

  for (int i = 0; i < BUFFER_SIZE; i++) {
    printf("%f ", samples[i]);
  }

  return 0;
}