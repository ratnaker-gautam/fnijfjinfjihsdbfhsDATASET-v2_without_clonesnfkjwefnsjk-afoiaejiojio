//Gemma-7B DATASET v1.0 Category: Digital signal processing ; Style: optimized
#include <stdio.h>
#include <math.h>

#define SAMPLE_RATE 44100
#define BUFFER_SIZE 1024

typedef struct {
  short samples[BUFFER_SIZE];
  int head, tail;
} SampleBuffer;

SampleBuffer sb;

void initialize_sample_buffer() {
  sb.head = 0;
  sb.tail = -1;
  for (int i = 0; i < BUFFER_SIZE; i++) {
    sb.samples[i] = 0;
  }
}

void enqueue_sample(short sample) {
  sb.samples[++sb.tail] = sample;
  if (sb.tail == sb.head - 1) {
    sb.head = (sb.head + 1) % BUFFER_SIZE;
  }
}

short dequeue_sample() {
  short sample = sb.samples[sb.head];
  sb.head = (sb.head + 1) % BUFFER_SIZE;
  return sample;
}

void main() {
  initialize_sample_buffer();

  // Generate a test tone
  for (int i = 0; i < 1000; i++) {
    short sample = sin(2 * M_PI * 440 * i / SAMPLE_RATE) * 1000;
    enqueue_sample(sample);
  }

  // Play back the tone
  for (int i = 0; i < 1000; i++) {
    short sample = dequeue_sample();
    printf("%hi ", sample);
  }

  printf("\n");
}