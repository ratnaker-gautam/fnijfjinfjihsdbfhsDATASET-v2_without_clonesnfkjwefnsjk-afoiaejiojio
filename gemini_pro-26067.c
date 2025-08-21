//GEMINI-pro DATASET v1.0 Category: CPU usage monitor ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define NUM_THREADS 8

typedef struct {
  int id;
  unsigned long long start_time;
  unsigned long long end_time;
} thread_data;

void *thread_main(void *arg) {
  thread_data *data = (thread_data *)arg;

  // Do some work
  srand(time(NULL));
  for (int i = 0; i < 1000000; i++) {
    int r = rand();
    r *= r;
  }

  // Record the end time
  data->end_time = clock();

  return NULL;
}

int main() {
  // Create the threads
  pthread_t threads[NUM_THREADS];
  thread_data data[NUM_THREADS];
  for (int i = 0; i < NUM_THREADS; i++) {
    data[i].id = i;
    data[i].start_time = clock();
    pthread_create(&threads[i], NULL, thread_main, &data[i]);
  }

  // Join the threads
  for (int i = 0; i < NUM_THREADS; i++) {
    pthread_join(threads[i], NULL);
  }

  // Calculate the total CPU time
  unsigned long long total_cpu_time = 0;
  for (int i = 0; i < NUM_THREADS; i++) {
    total_cpu_time += data[i].end_time - data[i].start_time;
  }

  // Print the total CPU time
  printf("Total CPU time: %llu\n", total_cpu_time);

  return 0;
}