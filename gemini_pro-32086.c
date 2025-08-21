//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <stdbool.h>

#define RED "\033[0;31m"
#define GREEN "\033[0;32m"
#define YELLOW "\033[0;33m"
#define RESET "\033[0m"

// Traffic light states
enum State { RED_STATE, YELLOW_STATE, GREEN_STATE };

// Traffic light timing
const int RED_LIGHT_DURATION = 60;
const int YELLOW_LIGHT_DURATION = 5;
const int GREEN_LIGHT_DURATION = 45;

// Current traffic light state
enum State current_state = RED_STATE;

// Thread to control the traffic light
pthread_t traffic_light_thread;

// Mutex to protect the current_state variable
pthread_mutex_t state_mutex = PTHREAD_MUTEX_INITIALIZER;

// Condition variable to wait for the traffic light state to change
pthread_cond_t state_cond = PTHREAD_COND_INITIALIZER;

// Function to run the traffic light thread
void *traffic_light_controller(void *args) {
  while (true) {
    // Acquire the mutex lock
    pthread_mutex_lock(&state_mutex);

    // Wait for the traffic light state to change
    pthread_cond_wait(&state_cond, &state_mutex);

    // Release the mutex lock
    pthread_mutex_unlock(&state_mutex);

    // Update the traffic light state
    switch (current_state) {
      case RED_STATE:
        printf("%sRED%s\n", RED, RESET);
        sleep(RED_LIGHT_DURATION);
        current_state = YELLOW_STATE;
        pthread_cond_signal(&state_cond);
        break;
      case YELLOW_STATE:
        printf("%sYELLOW%s\n", YELLOW, RESET);
        sleep(YELLOW_LIGHT_DURATION);
        current_state = GREEN_STATE;
        pthread_cond_signal(&state_cond);
        break;
      case GREEN_STATE:
        printf("%sGREEN%s\n", GREEN, RESET);
        sleep(GREEN_LIGHT_DURATION);
        current_state = RED_STATE;
        pthread_cond_signal(&state_cond);
        break;
    }
  }

  return NULL;
}

// Function to change the traffic light state
void change_state(enum State new_state) {
  // Acquire the mutex lock
  pthread_mutex_lock(&state_mutex);

  // Update the traffic light state
  current_state = new_state;

  // Signal the traffic light thread that the state has changed
  pthread_cond_signal(&state_cond);

  // Release the mutex lock
  pthread_mutex_unlock(&state_mutex);
}

// Main function
int main() {
  // Create the traffic light thread
  pthread_create(&traffic_light_thread, NULL, traffic_light_controller, NULL);

  // Wait for user input
  getchar();

  // Change the traffic light state to yellow
  change_state(YELLOW_STATE);

  // Wait for user input
  getchar();

  // Change the traffic light state to green
  change_state(GREEN_STATE);

  // Wait for user input
  getchar();

  // Change the traffic light state to red
  change_state(RED_STATE);

  // Wait for the traffic light thread to finish
  pthread_join(traffic_light_thread, NULL);

  return 0;
}