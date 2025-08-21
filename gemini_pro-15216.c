//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <pthread.h>

// Define the traffic light states
#define RED 0
#define GREEN 1
#define YELLOW 2

// Define the traffic light colors
#define RED_COLOR "\033[0;31m"
#define GREEN_COLOR "\033[0;32m"
#define YELLOW_COLOR "\033[0;33m"
#define RESET_COLOR "\033[0m"

// Define the traffic light timings
#define RED_TIME 5
#define GREEN_TIME 10
#define YELLOW_TIME 2

// Declare the traffic light state and color variables
int state = RED;
char *color = RED_COLOR;

// Declare the mutex and condition variable for thread synchronization
pthread_mutex_t lock;
pthread_cond_t cond;

// Declare the thread function for the traffic light controller
void *traffic_light_controller(void *arg) {
  while (1) {
    // Acquire the mutex lock
    pthread_mutex_lock(&lock);

    // Change the traffic light state and color
    switch (state) {
      case RED:
        color = RED_COLOR;
        printf("%s RED\n", RESET_COLOR);
        sleep(RED_TIME);
        state = GREEN;
        break;
      case GREEN:
        color = GREEN_COLOR;
        printf("%s GREEN\n", RESET_COLOR);
        sleep(GREEN_TIME);
        state = YELLOW;
        break;
      case YELLOW:
        color = YELLOW_COLOR;
        printf("%s YELLOW\n", RESET_COLOR);
        sleep(YELLOW_TIME);
        state = RED;
        break;
    }

    // Signal the condition variable to wake up the other thread
    pthread_cond_signal(&cond);

    // Release the mutex lock
    pthread_mutex_unlock(&lock);
  }

  return NULL;
}

int main(int argc, char *argv[]) {
  // Initialize the mutex and condition variable
  pthread_mutex_init(&lock, NULL);
  pthread_cond_init(&cond, NULL);

  // Create the traffic light controller thread
  pthread_t thread;
  pthread_create(&thread, NULL, traffic_light_controller, NULL);

  // Main loop to simulate the traffic light
  while (1) {
    // Acquire the mutex lock
    pthread_mutex_lock(&lock);

    // Wait for the condition variable to be signaled
    pthread_cond_wait(&cond, &lock);

    // Print the current traffic light state and color
    printf("%s %s\n", RESET_COLOR, color);

    // Release the mutex lock
    pthread_mutex_unlock(&lock);
  }

  // Join the traffic light controller thread
  pthread_join(thread, NULL);

  // Destroy the mutex and condition variable
  pthread_mutex_destroy(&lock);
  pthread_cond_destroy(&cond);

  return 0;
}