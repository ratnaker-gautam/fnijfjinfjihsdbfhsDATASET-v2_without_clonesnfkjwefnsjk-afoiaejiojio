//GEMINI-pro DATASET v1.0 Category: Threading Library Implementation ; Style: paranoid
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

// Our own paranoid thread library functions
pthread_t paranoid_pthread_create(pthread_t *thread, const pthread_attr_t *attr,
                                  void *(*start_routine)(void *), void *arg) {
  int ret;
  pthread_t new_thread;

  if (attr == NULL) {
    ret = pthread_create(&new_thread, NULL, start_routine, arg);
  } else {
    ret = pthread_create(&new_thread, attr, start_routine, arg);
  }
  if (ret != 0) {
    fprintf(stderr, "Paranoid pthread_create error: %s\n", strerror(ret));
    exit(EXIT_FAILURE);
  }

  // Paranoid: Check if the thread was actually created
  if (pthread_kill(new_thread, 0) != 0) {
    fprintf(stderr, "Paranoid pthread_create failed to create thread\n");
    exit(EXIT_FAILURE);
  }

  *thread = new_thread;
  return new_thread;
}

int paranoid_pthread_join(pthread_t thread, void **value_ptr) {
  int ret;

  ret = pthread_join(thread, value_ptr);
  if (ret != 0) {
    fprintf(stderr, "Paranoid pthread_join error: %s\n", strerror(ret));
    exit(EXIT_FAILURE);
  }

  // Paranoid: Check if the thread actually terminated
  if (pthread_kill(thread, 0) == 0) {
    fprintf(stderr, "Paranoid pthread_join failed to terminate thread\n");
    exit(EXIT_FAILURE);
  }

  return ret;
}

int paranoid_pthread_detach(pthread_t thread) {
  int ret;

  ret = pthread_detach(thread);
  if (ret != 0) {
    fprintf(stderr, "Paranoid pthread_detach error: %s\n", strerror(ret));
    exit(EXIT_FAILURE);
  }

  // Paranoid: Check if the thread was actually detached
  if (pthread_kill(thread, 0) == 0) {
    fprintf(stderr, "Paranoid pthread_detach failed to detach thread\n");
    exit(EXIT_FAILURE);
  }

  return ret;
}

int paranoid_pthread_cancel(pthread_t thread) {
  int ret;

  ret = pthread_cancel(thread);
  if (ret != 0) {
    fprintf(stderr, "Paranoid pthread_cancel error: %s\n", strerror(ret));
    exit(EXIT_FAILURE);
  }

  // Paranoid: Check if the thread was actually canceled
  if (pthread_kill(thread, 0) == 0) {
    fprintf(stderr, "Paranoid pthread_cancel failed to cancel thread\n");
    exit(EXIT_FAILURE);
  }

  return ret;
}

// Our main function to test our paranoid thread library functions
int main(int argc, char **argv) {
  pthread_t thread1, thread2;
  int ret;

  // Create two threads
  paranoid_pthread_create(&thread1, NULL, (void *(*)(void *))sleep, (void *)5);
  paranoid_pthread_create(&thread2, NULL, (void *(*)(void *))sleep, (void *)10);

  // Join the first thread
  paranoid_pthread_join(thread1, NULL);

  // Detach the second thread
  paranoid_pthread_detach(thread2);

  // Cancel the second thread (should have no effect since it's been detached)
  ret = paranoid_pthread_cancel(thread2);
  if (ret != 0) {
    fprintf(stderr, "Paranoid pthread_cancel error: %s\n", strerror(ret));
    exit(EXIT_FAILURE);
  }

  // Print a message
  printf("Main thread: Done!\n");

  return 0;
}