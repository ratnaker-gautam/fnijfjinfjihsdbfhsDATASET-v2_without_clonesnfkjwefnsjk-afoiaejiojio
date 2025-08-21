//GEMINI-pro DATASET v1.0 Category: Threading Library Implementation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Just a simple mutex to guard the shared 'x' variable
pthread_mutex_t x_lock = PTHREAD_MUTEX_INITIALIZER;

// Our shared global variable, initially set to 5
int x = 5;

void* thread_func(void* arg) {
  int local_x;

  // Lock the mutex before accessing 'x'
  pthread_mutex_lock(&x_lock);

  // Get the current value of 'x'
  local_x = x;

  // Unlock the mutex after accessing 'x'
  pthread_mutex_unlock(&x_lock);

  // Pretend to do some heavy computation
  sleep(1);

  // Lock the mutex before modifying 'x'
  pthread_mutex_lock(&x_lock);

  // Increment 'x' by 1
  x = local_x + 1;

  // Unlock the mutex after modifying 'x'
  pthread_mutex_unlock(&x_lock);

  return NULL;
}

int main() {
  pthread_t thread1, thread2;

  // Create two threads
  pthread_create(&thread1, NULL, thread_func, NULL);
  pthread_create(&thread2, NULL, thread_func, NULL);

  // Wait for the threads to finish
  pthread_join(thread1, NULL);
  pthread_join(thread2, NULL);

  // Print the final value of 'x'
  printf("The final value of 'x' is: %d\n", x);

  return 0;
}