//Falcon-180B DATASET v1.0 Category: Sorting ; Style: asynchronous
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

#define MAX_THREADS 10
#define MAX_NUMBERS 1000

int numbers[MAX_NUMBERS];
int num_threads;

void *thread_sort(void *arg) {
  int start, end, i, j;
  start = (int) arg;
  end = start + (MAX_NUMBERS / num_threads);

  for(i = start; i < end; i++) {
    for(j = i + 1; j < end; j++) {
      if(numbers[i] > numbers[j]) {
        int temp = numbers[i];
        numbers[i] = numbers[j];
        numbers[j] = temp;
      }
    }
  }

  pthread_exit(NULL);
}

int main() {
  int i;
  num_threads = MAX_THREADS;
  srand(time(NULL));

  // Fill the array with random numbers
  for(i = 0; i < MAX_NUMBERS; i++) {
    numbers[i] = rand() % 100;
  }

  // Create threads
  pthread_t threads[MAX_THREADS];
  int thread_id;
  for(thread_id = 0; thread_id < num_threads; thread_id++) {
    int thread_start = thread_id * (MAX_NUMBERS / num_threads);
    int thread_end = (thread_id + 1) * (MAX_NUMBERS / num_threads) - 1;
    if(thread_id == num_threads - 1) {
      thread_end = MAX_NUMBERS - 1;
    }

    pthread_create(&threads[thread_id], NULL, thread_sort, (void*)thread_start);
  }

  // Join threads
  for(thread_id = 0; thread_id < num_threads; thread_id++) {
    pthread_join(threads[thread_id], NULL);
  }

  // Print sorted array
  printf("Sorted array: ");
  for(i = 0; i < MAX_NUMBERS; i++) {
    printf("%d ", numbers[i]);
  }
  printf("\n");

  return 0;
}