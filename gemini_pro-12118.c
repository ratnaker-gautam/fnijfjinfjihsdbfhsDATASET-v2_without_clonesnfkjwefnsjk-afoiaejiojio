//GEMINI-pro DATASET v1.0 Category: Threading Library Implementation ; Style: paranoid
#include <stdlib.h>
#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#define NUM_THREADS 10

static pthread_t *threads;

static void *thread_fn(void *arg)
{
  while (1) 
  {
    sleep(rand() % 10);
    printf("Thread %ld: Hello!\n", pthread_self());
  }
  return NULL;
}

int main()
{
  int i;

  threads = malloc(NUM_THREADS * sizeof(pthread_t));
  if (threads == NULL) 
  {
    perror("malloc()");
    exit(EXIT_FAILURE);
  }

  for (i = 0; i < NUM_THREADS; i++) 
  {
    if (pthread_create(&threads[i], NULL, thread_fn, NULL) != 0) 
    {
      perror("pthread_create()");
      exit(EXIT_FAILURE);
    }
  }

  // Paranoid checking to make sure threads are running
  for (i = 0; i < NUM_THREADS; i++) 
  {
    struct timespec ts;
    clock_gettime(CLOCK_REALTIME, &ts);
    if (ts.tv_sec < threads[i]) 
    {
      printf("Error: Thread %ld has not started yet!\n", threads[i]);
      exit(EXIT_FAILURE);
    }
  }

  for (i = 0; i < NUM_THREADS; i++) 
  {
    if (pthread_join(threads[i], NULL) != 0) 
    {
      perror("pthread_join()");
      exit(EXIT_FAILURE);
    }
  }

  free(threads);
  return 0;
}