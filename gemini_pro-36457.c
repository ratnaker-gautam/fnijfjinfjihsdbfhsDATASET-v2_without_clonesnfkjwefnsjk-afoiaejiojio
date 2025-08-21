//GEMINI-pro DATASET v1.0 Category: Threading Library Implementation ; Style: surprised
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

// Our own custom "thread" type
typedef struct thread_struct {
  void* (*start_routine)(void*);  // Function to be executed by the thread
  void* arg;                      // Argument to be passed to the thread function
  pthread_t thread_id;           // Thread ID
  int status;                     // Thread status (0 = not started, 1 = running, 2 = finished)
} thread_t;

// Create a new thread
thread_t* thread_create(void* (*start_routine)(void*), void* arg) {
  thread_t* thread = malloc(sizeof(thread_t));
  if (thread == NULL) {
    return NULL;
  }

  thread->start_routine = start_routine;
  thread->arg = arg;
  thread->status = 0;

  // Create the thread using the pthread library
  if (pthread_create(&thread->thread_id, NULL, start_routine, arg) != 0) {
    free(thread);
    return NULL;
  }

  return thread;
}

// Wait for a thread to finish executing
void thread_join(thread_t* thread) {
  if (thread == NULL) {
    return;
  }

  // Wait for the thread to finish using the pthread library
  pthread_join(thread->thread_id, NULL);
  thread->status = 2;
}

// Get the ID of a thread
pthread_t thread_get_id(thread_t* thread) {
  if (thread == NULL) {
    return 0;
  }

  return thread->thread_id;
}

// Get the status of a thread
int thread_get_status(thread_t* thread) {
  if (thread == NULL) {
    return -1;
  }

  return thread->status;
}

// Surprise! This thread function prints a random number
void* surprise_thread_function(void* arg) {
  int random_number = rand() % 100;
  printf("Surprise! I'm a thread and I generated the number %d\n", random_number);
  return NULL;
}

int main() {
  // Create a thread using our custom thread library
  thread_t* thread = thread_create(surprise_thread_function, NULL);
  if (thread == NULL) {
    perror("Error creating thread");
    return EXIT_FAILURE;
  }

  // Wait for the thread to finish executing
  thread_join(thread);

  // Check if the thread finished successfully
  if (thread_get_status(thread) == 2) {
    printf("Thread finished successfully\n");
  } else {
    printf("Thread did not finish successfully\n");
  }

  // Free the thread
  free(thread);

  return EXIT_SUCCESS;
}