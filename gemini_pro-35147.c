//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>

// A semaphore to protect the shared variable 'state'
pthread_mutex_t state_mutex = PTHREAD_MUTEX_INITIALIZER;

// The current state of the traffic light
enum state {
  RED,
  YELLOW,
  GREEN
};

// The shared variable to store the current state of the traffic light
enum state state = RED;

// A condition variable to wait for the state to change
pthread_cond_t state_cond = PTHREAD_COND_INITIALIZER;

void *traffic_light_controller(void *arg) {
  while (1) {
    // Acquire the mutex to protect the shared variable 'state'
    pthread_mutex_lock(&state_mutex);

    // Wait for the state to change
    pthread_cond_wait(&state_cond, &state_mutex);

    // Change the state of the traffic light
    switch (state) {
      case RED:
        state = GREEN;
        printf("Green light on\n");
        break;
      case YELLOW:
        state = RED;
        printf("Yellow light off\n");
        break;
      case GREEN:
        state = YELLOW;
        printf("Green light off\n");
        break;
    }

    // Release the mutex
    pthread_mutex_unlock(&state_mutex);

    // Sleep for a second
    sleep(1);
  }

  return NULL;
}

int main() {
  // Create a thread to control the traffic light
  pthread_t thread;
  pthread_create(&thread, NULL, traffic_light_controller, NULL);

  // Wait for the thread to finish
  pthread_join(thread, NULL);

  return 0;
}