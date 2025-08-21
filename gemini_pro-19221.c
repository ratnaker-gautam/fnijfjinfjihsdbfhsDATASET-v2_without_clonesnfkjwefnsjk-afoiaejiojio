//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

// Surprise! This smart home light control program is a bit different.

// We're using threads to manage multiple light bulbs simultaneously.
// Each thread will control a specific light bulb, and we'll use a mutex to
// protect the shared data (the light bulb states).

// Define the number of light bulbs we want to control.
#define NUM_BULBS 5

// Define the mutex we'll use to protect the shared data.
pthread_mutex_t mutex;

// Define the thread function that will control each light bulb.
void *light_bulb_thread(void *arg) {
  // Get the light bulb number from the argument.
  int light_bulb_number = *(int *)arg;

  // Initialize the light bulb state to off.
  int light_bulb_state = 0;

  // Loop forever, waiting for commands to turn the light bulb on or off.
  while (1) {
    // Lock the mutex to protect the shared data.
    pthread_mutex_lock(&mutex);

    // Check if the light bulb is supposed to be on or off.
    if (light_bulb_state == 0) {
      // The light bulb is supposed to be off. Print a message and turn the light bulb off.
      printf("Turning light bulb %d off.\n", light_bulb_number);
      light_bulb_state = 0;
    } else {
      // The light bulb is supposed to be on. Print a message and turn the light bulb on.
      printf("Turning light bulb %d on.\n", light_bulb_number);
      light_bulb_state = 1;
    }

    // Unlock the mutex to release the shared data.
    pthread_mutex_unlock(&mutex);

    // Sleep for a random amount of time to simulate the delay of turning the light bulb on or off.
    usleep(rand() % 1000000);
  }

  // Return NULL to indicate that the thread has finished.
  return NULL;
}

// Define the main function.
int main(int argc, char *argv[]) {
    // Initialize the mutex.
  pthread_mutex_init(&mutex, NULL);

  // Create an array of thread IDs.
  pthread_t thread_ids[NUM_BULBS];

  // Create a thread for each light bulb.
  for (int i = 0; i < NUM_BULBS; i++) {
    // Create the thread.
    pthread_create(&thread_ids[i], NULL, light_bulb_thread, (void *)&i);
  }

  // Join the threads.
  for (int i = 0; i < NUM_BULBS; i++) {
    pthread_join(thread_ids[i], NULL);
  }

  // Destroy the mutex.
  pthread_mutex_destroy(&mutex);

  // Exit the program.
  return 0;
}